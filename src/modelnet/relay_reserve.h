// Copyright (c) 2026 The BTX developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or https://opensource.org/license/mit/.

#ifndef BITCOIN_MODELNET_RELAY_RESERVE_H
#define BITCOIN_MODELNET_RELAY_RESERVE_H

#include <univalue.h>

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace modelnet {

constexpr int64_t RELAY_DEFAULT_TTL_MS = 60 * 60 * 1000;
constexpr uint64_t RELAY_DEFAULT_BYTE_CEILING = 32ull << 20;
constexpr int RELAY_DEFAULT_CONN_CEILING = 4;
constexpr int RELAY_DEFAULT_STREAM_CEILING = 8;
constexpr int RELAY_MAX_RESERVATIONS = 128;
constexpr int RELAY_MAX_PER_IDENTITY = 2;
constexpr int RELAY_MAX_PER_NETGROUP = 8;
constexpr int64_t RELAY_IDLE_MS = 2 * 60 * 1000;

struct RelayReservation {
    std::string reservation_id;
    std::string service_id;
    std::string netgroup;
    std::string relay_endpoint;
    std::string reserver_pin;
    bool reverse{false};
    int64_t expiry_ms{0};
    uint64_t byte_ceiling{RELAY_DEFAULT_BYTE_CEILING};
    int conn_ceiling{RELAY_DEFAULT_CONN_CEILING};
    int stream_ceiling{RELAY_DEFAULT_STREAM_CEILING};
    uint64_t bytes_used{0};
    uint64_t bytes_pending{0};
    int conns{0};
    int streams{0};
    int64_t last_activity_ms{0};
};

struct RelayLimits {
    int64_t ttl_ms{RELAY_DEFAULT_TTL_MS};
    uint64_t byte_ceiling{RELAY_DEFAULT_BYTE_CEILING};
    int conn_ceiling{RELAY_DEFAULT_CONN_CEILING};
    int stream_ceiling{RELAY_DEFAULT_STREAM_CEILING};
    int max_reservations{RELAY_MAX_RESERVATIONS};
    int max_per_identity{RELAY_MAX_PER_IDENTITY};
    int max_per_netgroup{RELAY_MAX_PER_NETGROUP};
    int64_t idle_ms{RELAY_IDLE_MS};
};

class RelayTable {
    RelayLimits m_lim;
    std::vector<RelayReservation> m_rsvp;
    uint64_t m_forwarded{0};
    int m_active_fwd{0};

public:
    explicit RelayTable(RelayLimits lim = {});

    bool Reserve(const std::string& service_id, const std::string& netgroup,
                  const std::string& relay_endpoint, int64_t now_ms,
                  RelayReservation& out, std::string& err);
    /** NAT host reservation: no public dial-back. The relay splices a reverse circuit. */
    bool ReserveReverse(const std::string& service_id, const std::string& netgroup,
                         const std::string& relay_endpoint, const std::string& reserver_pin,
                         int64_t now_ms, RelayReservation& out, std::string& err);
    void Expire(int64_t now_ms);
    bool AllowForward(const std::string& reservation_id, uint64_t nbytes, int64_t now_ms, std::string& err);
    // Callers serialize table access. Pending claims count against the shared ceiling.
    uint64_t ReserveForwardBytes(const std::string& reservation_id, uint64_t max_bytes, int64_t now_ms);
    bool FinishForwardBytes(const std::string& reservation_id, uint64_t reserved_bytes,
                            uint64_t forwarded_bytes, int64_t now_ms);
    uint64_t AddForwardedBytes(const std::string& reservation_id, uint64_t nbytes, int64_t now_ms);
    void CloseConn(const std::string& reservation_id);
    bool Touch(const std::string& reservation_id, int64_t now_ms);
    bool Has(const std::string& reservation_id) const;
    bool Get(const std::string& reservation_id, RelayReservation& out) const;
    std::vector<RelayReservation> ForIdentity(const std::string& service_id) const;
    std::string Alternate(const std::string& dead_relay, const std::string& service_id) const;
    UniValue StatusJson() const;
    uint64_t ForwardedBytes() const { return m_forwarded; }
    size_t Size() const { return m_rsvp.size(); }

private:
    bool ReserveCommon(const std::string& service_id, const std::string& netgroup,
                        const std::string& relay_endpoint, const std::string& reserver_pin,
                        bool reverse, int64_t now_ms, RelayReservation& out, std::string& err);
};

struct PunchPlan {
    std::string via_relay;
    std::string reservation_id;
    std::vector<std::string> local_candidates;
    std::vector<std::string> remote_candidates;
    int64_t rtt_ms{0};
    int64_t attempt_at_ms{0};
    int attempts{0};
    int max_attempts{3};
};

enum class PunchResult {
    DIRECT_OK = 0,
    RETAIN_RELAY = 1,
    RETRY_LATER = 2,
};

bool PlanHolePunch(const std::vector<std::string>& local_cands,
                    const std::vector<std::string>& remote_cands,
                    int64_t now_ms, int64_t rtt_ms, PunchPlan& out, std::string& err);
PunchResult RecordPunchAttempt(PunchPlan& plan, bool direct_transport, bool pq1_ok, bool identity_match,
                              bool network_changed);
bool PunchIdentityIndependentOfRelay();

constexpr const char* RELAY_CIRCUIT_MAGIC = "BTXRELAY1";
constexpr int64_t RELAY_CIRCUIT_WAIT_MS = 15000;

enum class RelayCircuitRole { CLIENT = 0, HOST = 1 };

struct RelayCircuitAttach {
    std::string circuit_id;
    RelayCircuitRole role{RelayCircuitRole::CLIENT};
};

bool ParseRelayCircuitAttach(const std::string& line, RelayCircuitAttach& out, std::string& err);
std::string FormatRelayCircuitAttach(const std::string& circuit_id, RelayCircuitRole role);

/** Matches the two raw TCP sides of a reverse relay circuit. */
class RelayCircuitHub {
    struct Slot {
        std::string reservation_id;
        int client_fd{-1};
        int host_fd{-1};
        int64_t created_ms{0};
        bool taken{false};
    };
    std::map<std::string, Slot> m_slots;

public:
    bool Create(const std::string& reservation_id, int64_t now_ms, std::string& circuit_id, std::string& err);
    std::vector<std::string> PendingFor(const std::string& reservation_id) const;
    /** Stores fd. When both sides are present, writes client_fd/host_fd and returns true. */
    bool Attach(const std::string& circuit_id, RelayCircuitRole role, int fd, int& client_fd, int& host_fd,
                std::string& reservation_id, std::string& err);
    void Expire(int64_t now_ms, int64_t max_age_ms = RELAY_CIRCUIT_WAIT_MS);
    void Drop(const std::string& circuit_id);
};

} // namespace modelnet

#endif // BITCOIN_MODELNET_RELAY_RESERVE_H
