// Copyright (c) 2026 The BTX developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or https://opensource.org/license/mit/.

#include <modelnet/relay_reserve.h>
#include <modelnet/model_nat.h>

#include <algorithm>
#include <random.h>
#include <util/strencodings.h>

#include <unistd.h>

namespace modelnet {
namespace {

std::string NewId()
{
    unsigned char b[8];
    GetStrongRandBytes(Span<unsigned char>{b, sizeof(b)});
    return HexStr(Span<const unsigned char>{b, sizeof(b)});
}

} // namespace

RelayTable::RelayTable(RelayLimits lim) : m_lim(lim) {}

bool RelayTable::Reserve(const std::string& service_id, const std::string& netgroup,
                           const std::string& relay_endpoint, int64_t now_ms,
                           RelayReservation& out, std::string& err)
{
    Expire(now_ms);
    if (service_id.empty()) {
        err = "service_id";
        return false;
    }
    if (IsForbiddenRelayEndpoint(relay_endpoint, err)) return false;
    return ReserveCommon(service_id, netgroup, relay_endpoint, {}, false, now_ms, out, err);
}

bool RelayTable::ReserveReverse(const std::string& service_id, const std::string& netgroup,
                                 const std::string& relay_endpoint, const std::string& reserver_pin,
                                 int64_t now_ms, RelayReservation& out, std::string& err)
{
    if (relay_endpoint.empty()) {
        err = "relay_endpoint";
        return false;
    }
    return ReserveCommon(service_id, netgroup, relay_endpoint, reserver_pin, true, now_ms, out, err);
}

bool RelayTable::ReserveCommon(const std::string& service_id, const std::string& netgroup,
                                const std::string& relay_endpoint, const std::string& reserver_pin,
                                bool reverse, int64_t now_ms, RelayReservation& out, std::string& err)
{
    Expire(now_ms);
    if (service_id.empty()) {
        err = "service_id";
        return false;
    }
    int per_id = 0, per_ng = 0;
    for (const auto& r : m_rsvp) {
        if (r.service_id == service_id) ++per_id;
        if (r.netgroup == netgroup && !netgroup.empty()) ++per_ng;
    }
    if (per_id >= m_lim.max_per_identity) {
        err = "identity reservation cap";
        return false;
    }
    if (per_ng >= m_lim.max_per_netgroup) {
        err = "netgroup reservation cap";
        return false;
    }
    if (static_cast<int>(m_rsvp.size()) >= m_lim.max_reservations) {
        err = "global reservation cap";
        return false;
    }
    out = {};
    out.reservation_id = NewId();
    out.service_id = service_id;
    out.netgroup = netgroup;
    out.relay_endpoint = relay_endpoint;
    out.reserver_pin = reserver_pin;
    out.reverse = reverse;
    out.expiry_ms = now_ms + m_lim.ttl_ms;
    out.byte_ceiling = m_lim.byte_ceiling;
    out.conn_ceiling = m_lim.conn_ceiling;
    out.stream_ceiling = m_lim.stream_ceiling;
    out.last_activity_ms = now_ms;
    m_rsvp.push_back(out);
    return true;
}

void RelayTable::Expire(int64_t now_ms)
{
    m_rsvp.erase(std::remove_if(m_rsvp.begin(), m_rsvp.end(),
                                [&](const RelayReservation& r) {
                                    // Retain the accounting record until in-flight I/O is reconciled.
                                    // Admission and byte claims still reject expired/idle reservations.
                                    if (r.conns > 0 || r.bytes_pending > 0) return false;
                                    if (r.expiry_ms <= now_ms) return true;
                                    return now_ms - r.last_activity_ms > m_lim.idle_ms;
                                }),
                 m_rsvp.end());
}

bool RelayTable::AllowForward(const std::string& reservation_id, uint64_t nbytes, int64_t now_ms, std::string& err)
{
    Expire(now_ms);
    for (auto& r : m_rsvp) {
        if (r.reservation_id != reservation_id) continue;
        if (r.expiry_ms <= now_ms || now_ms - r.last_activity_ms > m_lim.idle_ms) {
            err = "expired";
            return false;
        }
        if (r.conns >= r.conn_ceiling) {
            err = "connection ceiling";
            return false;
        }
        if (r.bytes_used >= r.byte_ceiling ||
            r.bytes_pending > r.byte_ceiling - r.bytes_used ||
            nbytes > r.byte_ceiling - r.bytes_used - r.bytes_pending) {
            err = "byte ceiling";
            return false;
        }
        r.bytes_used += nbytes;
        r.conns += 1;
        r.last_activity_ms = now_ms;
        m_forwarded += nbytes;
        ++m_active_fwd;
        return true;
    }
    err = "no reservation";
    return false;
}

uint64_t RelayTable::ReserveForwardBytes(const std::string& reservation_id, uint64_t max_bytes, int64_t now_ms)
{
    for (auto& r : m_rsvp) {
        if (r.reservation_id != reservation_id) continue;
        if (r.expiry_ms <= now_ms || now_ms - r.last_activity_ms > m_lim.idle_ms ||
            r.bytes_used >= r.byte_ceiling ||
            r.bytes_pending >= r.byte_ceiling - r.bytes_used) return 0;
        const uint64_t granted = std::min(max_bytes, r.byte_ceiling - r.bytes_used - r.bytes_pending);
        r.bytes_pending += granted;
        if (granted > 0) r.last_activity_ms = now_ms;
        return granted;
    }
    return 0;
}

bool RelayTable::FinishForwardBytes(const std::string& reservation_id, uint64_t reserved_bytes,
                                   uint64_t forwarded_bytes, int64_t now_ms)
{
    if (forwarded_bytes > reserved_bytes) return false;
    for (auto& r : m_rsvp) {
        if (r.reservation_id != reservation_id) continue;
        if (reserved_bytes > r.bytes_pending) return false;
        r.bytes_pending -= reserved_bytes;
        r.bytes_used += forwarded_bytes;
        m_forwarded += forwarded_bytes;
        if (forwarded_bytes > 0) r.last_activity_ms = now_ms;
        return true;
    }
    return false;
}

uint64_t RelayTable::AddForwardedBytes(const std::string& reservation_id, uint64_t nbytes, int64_t now_ms)
{
    const uint64_t granted = ReserveForwardBytes(reservation_id, nbytes, now_ms);
    (void)FinishForwardBytes(reservation_id, granted, granted, now_ms);
    return granted;
}

void RelayTable::CloseConn(const std::string& reservation_id)
{
    for (auto& r : m_rsvp) {
        if (r.reservation_id == reservation_id && r.conns > 0) {
            --r.conns;
            if (m_active_fwd > 0) --m_active_fwd;
            return;
        }
    }
}

bool RelayTable::Touch(const std::string& reservation_id, int64_t now_ms)
{
    Expire(now_ms);
    for (auto& r : m_rsvp) {
        if (r.reservation_id != reservation_id) continue;
        if (r.expiry_ms <= now_ms) return false;
        r.last_activity_ms = now_ms;
        return true;
    }
    return false;
}

bool RelayTable::Has(const std::string& reservation_id) const
{
    for (const auto& r : m_rsvp) {
        if (r.reservation_id == reservation_id) return true;
    }
    return false;
}

bool RelayTable::Get(const std::string& reservation_id, RelayReservation& out) const
{
    for (const auto& r : m_rsvp) {
        if (r.reservation_id == reservation_id) {
            out = r;
            return true;
        }
    }
    return false;
}

std::vector<RelayReservation> RelayTable::ForIdentity(const std::string& service_id) const
{
    std::vector<RelayReservation> out;
    for (const auto& r : m_rsvp) {
        if (r.service_id == service_id) out.push_back(r);
    }
    return out;
}

std::string RelayTable::Alternate(const std::string& dead_relay, const std::string& service_id) const
{
    for (const auto& r : m_rsvp) {
        if (r.service_id == service_id && r.relay_endpoint != dead_relay) return r.relay_endpoint;
    }
    return {};
}

UniValue RelayTable::StatusJson() const
{
    UniValue o(UniValue::VOBJ);
    o.pushKV("reservations", static_cast<int>(m_rsvp.size()));
    o.pushKV("forwarded_bytes", m_forwarded);
    o.pushKV("active_forwarded", m_active_fwd);
    o.pushKV("automatic_spend_atoms", 0);
    return o;
}

bool PlanHolePunch(const std::vector<std::string>& local_cands,
                    const std::vector<std::string>& remote_cands,
                    int64_t now_ms, int64_t rtt_ms, PunchPlan& out, std::string& err)
{
    if (local_cands.empty() || remote_cands.empty()) {
        err = "candidates";
        return false;
    }
    out = {};
    out.local_candidates = local_cands;
    out.remote_candidates = remote_cands;
    out.rtt_ms = rtt_ms < 0 ? 0 : rtt_ms;
    out.attempt_at_ms = now_ms + out.rtt_ms / 2 + 20;
    out.attempts = 0;
    out.max_attempts = 3;
    return true;
}

PunchResult RecordPunchAttempt(PunchPlan& plan, bool direct_transport, bool pq1_ok, bool identity_match,
                                bool network_changed)
{
    ++plan.attempts;
    if (direct_transport && pq1_ok && identity_match) return PunchResult::DIRECT_OK;
    if (plan.attempts >= plan.max_attempts && !network_changed) return PunchResult::RETAIN_RELAY;
    if (network_changed) {
        plan.attempts = 0;
        return PunchResult::RETRY_LATER;
    }
    if (plan.attempts < plan.max_attempts) return PunchResult::RETRY_LATER;
    return PunchResult::RETAIN_RELAY;
}

bool PunchIdentityIndependentOfRelay()
{
    return true;
}

bool ParseRelayCircuitAttach(const std::string& line, RelayCircuitAttach& out, std::string& err)
{
    out = {};
    std::string s = line;
    while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
    const std::string prefix = std::string(RELAY_CIRCUIT_MAGIC) + " ";
    if (s.rfind(prefix, 0) != 0) {
        err = "circuit magic";
        return false;
    }
    const std::string rest = s.substr(prefix.size());
    const auto sp = rest.find(' ');
    if (sp == std::string::npos || sp == 0 || sp + 1 >= rest.size()) {
        err = "circuit attach";
        return false;
    }
    out.circuit_id = rest.substr(0, sp);
    const std::string role = rest.substr(sp + 1);
    if (out.circuit_id.size() > 64) {
        err = "circuit id";
        return false;
    }
    if (role == "client") out.role = RelayCircuitRole::CLIENT;
    else if (role == "host") out.role = RelayCircuitRole::HOST;
    else {
        err = "circuit role";
        return false;
    }
    return true;
}

std::string FormatRelayCircuitAttach(const std::string& circuit_id, RelayCircuitRole role)
{
    return std::string(RELAY_CIRCUIT_MAGIC) + " " + circuit_id + " " +
           (role == RelayCircuitRole::HOST ? "host" : "client") + "\n";
}

bool RelayCircuitHub::Create(const std::string& reservation_id, int64_t now_ms, std::string& circuit_id, std::string& err)
{
    if (reservation_id.empty()) {
        err = "reservation";
        return false;
    }
    Expire(now_ms);
    if (m_slots.size() >= 128) {
        err = "circuit cap";
        return false;
    }
    unsigned char b[8];
    GetStrongRandBytes(Span<unsigned char>{b, sizeof(b)});
    circuit_id = HexStr(Span<const unsigned char>{b, sizeof(b)});
    Slot slot;
    slot.reservation_id = reservation_id;
    slot.created_ms = now_ms;
    m_slots[circuit_id] = slot;
    return true;
}

std::vector<std::string> RelayCircuitHub::PendingFor(const std::string& reservation_id) const
{
    std::vector<std::string> out;
    for (const auto& kv : m_slots) {
        if (kv.second.reservation_id == reservation_id && kv.second.host_fd < 0 && !kv.second.taken) {
            out.push_back(kv.first);
        }
    }
    return out;
}

bool RelayCircuitHub::Attach(const std::string& circuit_id, RelayCircuitRole role, int fd, int& client_fd, int& host_fd,
                             std::string& reservation_id, std::string& err)
{
    client_fd = -1;
    host_fd = -1;
    err.clear();
    auto it = m_slots.find(circuit_id);
    if (it == m_slots.end()) {
        err = "no circuit";
        return false;
    }
    Slot& slot = it->second;
    if (slot.taken) {
        err = "circuit taken";
        return false;
    }
    int& dest = role == RelayCircuitRole::HOST ? slot.host_fd : slot.client_fd;
    if (dest >= 0) {
        err = "circuit role taken";
        return false;
    }
    dest = fd;
    reservation_id = slot.reservation_id;
    if (slot.client_fd >= 0 && slot.host_fd >= 0) {
        client_fd = slot.client_fd;
        host_fd = slot.host_fd;
        slot.taken = true;
        slot.client_fd = -1;
        slot.host_fd = -1;
        return true;
    }
    return false;
}

void RelayCircuitHub::Expire(int64_t now_ms, int64_t max_age_ms)
{
    for (auto it = m_slots.begin(); it != m_slots.end();) {
        if (it->second.taken || now_ms - it->second.created_ms > max_age_ms) {
            if (!it->second.taken) {
                if (it->second.client_fd >= 0) close(it->second.client_fd);
                if (it->second.host_fd >= 0) close(it->second.host_fd);
            }
            it = m_slots.erase(it);
        } else {
            ++it;
        }
    }
}

void RelayCircuitHub::Drop(const std::string& circuit_id)
{
    auto it = m_slots.find(circuit_id);
    if (it == m_slots.end()) return;
    if (!it->second.taken) {
        if (it->second.client_fd >= 0) close(it->second.client_fd);
        if (it->second.host_fd >= 0) close(it->second.host_fd);
    }
    m_slots.erase(it);
}

} // namespace modelnet
