// Copyright (c) 2026 The BTX developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or https://opensource.org/license/mit/.

#include <modelnet/supervisor.h>

#include <logging.h>
#include <modelnet/helper.h>
#include <modelnet/profile.h>
#include <tinyformat.h>
#include <univalue.h>
#include <util/fs.h>
#include <util/strencodings.h>
#include <util/string.h>

#include <cerrno>
#include <chrono>
#include <csignal>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <system_error>
#include <thread>

#ifndef WIN32
#include <fcntl.h>
#include <poll.h>
#include <spawn.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <sys/wait.h>
#ifdef __linux__
#include <sys/syscall.h>
#endif
#include <unistd.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
extern char** environ;
#else
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <afunix.h>
#include <windows.h>
#endif

namespace modelnet {
namespace {

HelperSupervisor* g_managed = nullptr;

#ifdef WIN32
std::wstring Utf8ToWide(const std::string& s)
{
    if (s.empty()) return {};
    const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), nullptr, 0);
    if (n <= 0) return {};
    std::wstring out(static_cast<size_t>(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), out.data(), n);
    return out;
}

std::string WideToUtf8(const wchar_t* s, int len = -1)
{
    if (!s || (len == 0)) return {};
    const int n = WideCharToMultiByte(CP_UTF8, 0, s, len, nullptr, 0, nullptr, nullptr);
    if (n <= 0) return {};
    std::string out(static_cast<size_t>(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, s, len, out.data(), n, nullptr, nullptr);
    if (len < 0 && !out.empty() && out.back() == '\0') out.pop_back();
    return out;
}

std::wstring QuoteWindowsArg(const std::wstring& arg)
{
    if (!arg.empty() && arg.find_first_of(L" \t\n\v\"") == std::wstring::npos) {
        return arg;
    }
    std::wstring out;
    out.push_back(L'"');
    for (auto it = arg.begin();; ++it) {
        size_t backslashes = 0;
        while (it != arg.end() && *it == L'\\') {
            ++it;
            ++backslashes;
        }
        if (it == arg.end()) {
            out.append(backslashes * 2, L'\\');
            break;
        } else if (*it == L'"') {
            out.append(backslashes * 2 + 1, L'\\');
            out.push_back(L'"');
        } else {
            out.append(backslashes, L'\\');
            out.push_back(*it);
        }
    }
    out.push_back(L'"');
    return out;
}

std::vector<wchar_t> BuildSanitizedWindowsEnvBlock()
{
    std::vector<wchar_t> block;
    LPWCH raw = GetEnvironmentStringsW();
    if (raw) {
        for (const wchar_t* p = raw; *p != L'\0'; p += wcslen(p) + 1) {
            const std::wstring entry(p);
            const auto eq = entry.find(L'=');
            // Skip Windows drive-current-directory pseudo-vars like "=C:=..." (eq == 0)
            // only if empty key; otherwise check wallet secret filter on the key.
            if (eq != 0) {
                const std::wstring wkey = eq == std::wstring::npos ? entry : entry.substr(0, eq);
                if (EnvLooksLikeWalletSecret(WideToUtf8(wkey.c_str(), static_cast<int>(wkey.size())))) {
                    continue;
                }
            }
            block.insert(block.end(), entry.begin(), entry.end());
            block.push_back(L'\0');
        }
        FreeEnvironmentStringsW(raw);
    }
    const std::wstring watch = L"BTX_HELPER_PARENT_WATCH=1";
    block.insert(block.end(), watch.begin(), watch.end());
    block.push_back(L'\0');
    block.push_back(L'\0');
    return block;
}
#endif

} // namespace

fs::path SelfExeDir()
{
#ifndef WIN32
#ifdef __linux__
    char buf[4096];
    const ssize_t n = readlink("/proc/self/exe", buf, sizeof(buf) - 1);
    if (n > 0) {
        buf[n] = 0;
        return fs::path(buf).parent_path();
    }
#endif
#ifdef __APPLE__
    char buf[4096];
    uint32_t sz = sizeof(buf);
    if (_NSGetExecutablePath(buf, &sz) == 0) {
        return fs::path(buf).parent_path();
    }
#endif
#else
    std::vector<wchar_t> buf(32768);
    const DWORD n = GetModuleFileNameW(nullptr, buf.data(), static_cast<DWORD>(buf.size()));
    if (n > 0 && n < buf.size()) {
        return fs::path(std::wstring(buf.data(), n)).parent_path();
    }
#endif
    return {};
}

namespace {

bool SocketReady(const fs::path& sock, std::string& err, std::atomic<bool>* stop)
{
    const fs::path path = UnixRpcListenPath(sock);
    if (!UnixSocketSafeToAdopt(path, err)) return false;
    UniValue result;
    UniValue params(UniValue::VARR);
    return CallUnixRpc(path, "getmodelnetworkinfo", params, result, err, stop, /*reply_timeout_ms=*/0, /*check_peer=*/true);
}

} // namespace

const char* HelperStateName(HelperState s)
{
    switch (s) {
    case HelperState::DISABLED: return "DISABLED";
    case HelperState::STARTING: return "STARTING";
    case HelperState::READY: return "READY";
    case HelperState::DEGRADED: return "DEGRADED";
    case HelperState::FAILED_RETRYING: return "FAILED_RETRYING";
    }
    return "DISABLED";
}

bool EnvLooksLikeWalletSecret(const std::string& key)
{
    const std::string k = ToLower(key);
    if (k.find("cookie") != std::string::npos) return true;
    if (k.find("wallet") != std::string::npos) return true;
    if (k == "rpcuser" || k == "rpcpassword" || k == "rpcauth") return true;
    if (k.rfind("rpc", 0) == 0 && (k.find("user") != std::string::npos || k.find("pass") != std::string::npos || k.find("auth") != std::string::npos)) {
        return true;
    }
    if (k.find("mnemonic") != std::string::npos || k.find("seed_phrase") != std::string::npos) return true;
    if (k == "bitcoin_cookie" || k.find("btx_wallet") != std::string::npos) return true;
    return false;
}

std::vector<std::string> SanitizeHelperEnv(char** envp)
{
    std::vector<std::string> out;
    if (!envp) return out;
    for (char** p = envp; p && *p; ++p) {
        const std::string e = *p;
        const auto eq = e.find('=');
        const std::string key = eq == std::string::npos ? e : e.substr(0, eq);
        if (EnvLooksLikeWalletSecret(key)) continue;
        out.push_back(e);
    }
    return out;
}

std::vector<std::string> BuildHelperArgv(const HelperLaunchConfig& launch)
{
    // The supervisor survives child replacement; live profile changes do not.
    // Reapply the same explicit-option precedence used by node initialization.
    HelperLaunchConfig cfg = launch;
    OperatorProfile profile;
    ProfilePolicy policy;
    std::string profile_err;
    if (launch.explicit_profile) {
        policy = ResolveProfile(*launch.explicit_profile, launch.profile_overrides);
        ApplyProfileToLaunchConfig(policy, cfg);
    } else if (LoadOperatorProfile(OperatorProfilePath(launch.modeldir), profile, policy, profile_err)) {
        policy = ApplyProfileOverrides(policy, launch.profile_overrides);
        ApplyProfileToLaunchConfig(policy, cfg);
    }
    std::vector<std::string> argv;
    argv.push_back(fs::PathToString(cfg.helper_exe));
    argv.push_back("-modeldir=" + fs::PathToString(cfg.modeldir));
    argv.push_back("-modelrpcsocket=" + fs::PathToString(cfg.rpc_socket));
    argv.push_back("-modelstorage=" + (cfg.storage_arg.empty() ? std::string("auto") : cfg.storage_arg));
    argv.push_back("-modelseed=" + (cfg.seed.empty() ? std::string("auto") : cfg.seed));
    if (!cfg.bind.empty()) argv.push_back("-modelbind=" + cfg.bind);
    if (!cfg.bind.empty() && !cfg.natpmp) argv.push_back("-modelnatpmp=0");
    if (cfg.preserve_rare) argv.push_back("-modelpreserverare");
    if (!cfg.follow_peers) argv.push_back("-modelfollowpeers=0");
    if (!cfg.lan_discovery) argv.push_back("-modellandiscovery=0");
    for (const auto& proxy : cfg.proxies) argv.push_back("-modelproxy=" + proxy);
    if (!cfg.proxies.empty() && !cfg.proxy_randomize) argv.push_back("-modelproxyrandomize=0");
    for (const auto& net : cfg.onlynets) argv.push_back("-modelonlynet=" + net);
    for (const auto& peer : cfg.peers) {
        if (!peer.empty()) argv.push_back("-modelpeer=" + peer);
    }
    if (cfg.auto_cap_bytes > 0) argv.push_back("-modelstorageautocap=" + std::to_string(cfg.auto_cap_bytes));
    if (cfg.reserve_bytes > 0) argv.push_back("-modelfreespacereserve=" + std::to_string(cfg.reserve_bytes));
    if (cfg.upload_bps > 0) argv.push_back("-modeluploadlimit=" + std::to_string(cfg.upload_bps));
    if (!cfg.watch_dir.empty()) argv.push_back("-modelwatch=" + cfg.watch_dir);
    if (cfg.relay) argv.push_back("-modelrelay");
    if (!cfg.pwc_chain.empty()) argv.push_back("-pwcchain=" + cfg.pwc_chain);
    if (!cfg.qualification_file.empty()) argv.push_back("-computequalificationfile=" + cfg.qualification_file);
    if (!cfg.commercial_book.empty()) argv.push_back("-modelcommercialbook=" + cfg.commercial_book);
    if (!cfg.crypto_manifest.empty()) argv.push_back("-modelcryptomanifest=" + cfg.crypto_manifest);
    if (cfg.host_mode == HostMode::AUTO) argv.push_back("-modelhost=auto");
    else if (cfg.host_mode == HostMode::ON) argv.push_back("-modelhost=1");
    return argv;
}

void ApplyProfileToLaunchConfig(const ProfilePolicy& policy, HelperLaunchConfig& cfg)
{
    cfg.relay = policy.relay;
    cfg.index = policy.index;
    cfg.host_mode = policy.host_mode;
    if (!policy.storage_arg.empty()) cfg.storage_arg = policy.storage_arg;
    cfg.auto_cap_bytes = policy.auto_cap_bytes;
    cfg.upload_bps = policy.upload_bps;
    cfg.follow_peers = policy.follow_peers;
    cfg.preserve_rare = policy.preserve_rare;
    if (!policy.seed.empty()) cfg.seed = policy.seed;
}

void ApplyHelperNetworkInfo(HelperStatus& st, const UniValue& result)
{
    try {
        if (result.exists("advertised_host")) {
            const UniValue& v = result["advertised_host"];
            if (v.isBool()) st.advertised_host = v.get_bool();
            else if (v.isNum()) st.advertised_host = v.getInt<int>() != 0;
        }
        if (result.exists("public_host_reachable")) {
            const UniValue& v = result["public_host_reachable"];
            if (v.isBool()) st.public_host_reachable = v.get_bool();
            else if (v.isNum()) st.public_host_reachable = v.getInt<int>() != 0;
        }
    } catch (const std::exception&) {
        st.advertised_host = false;
        st.public_host_reachable = false;
    }
}

bool ArgvContainsWalletMaterial(const std::vector<std::string>& argv)
{
    for (size_t i = 0; i < argv.size(); ++i) {
        // argv[0] and the path options name places the operator chose: a
        // folder called "wallets" or an account called "Cookie" is not wallet
        // material. Their option names and every other value are still checked.
        if (i == 0) continue;
        const std::string& a = argv[i];
        const std::string key = a.substr(0, a.find('='));
        const bool path_option = key != a && (key == "-modeldir" || key == "-modelrpcsocket" ||
                                              key == "-modelwatch" || key == "-computequalificationfile" ||
                                              key == "-modelcryptomanifest" || key == "-modelcommercialbook");
        const std::string l = ToLower(path_option ? key : a);
        if (l.find("wallet") != std::string::npos) return true;
        if (l.find("cookie") != std::string::npos) return true;
        if (l.find("rpcpassword") != std::string::npos || l.find("rpcuser") != std::string::npos) return true;
        if (l.find("mnemonic") != std::string::npos) return true;
    }
    return false;
}

int NextBackoffMs(int fail_count, uint32_t jitter)
{
    static const int kSteps[] = {1000, 2000, 5000, 10000, 30000, 60000};
    int idx = fail_count;
    if (idx < 0) idx = 0;
    if (idx > 5) idx = 5;
    const int base = kSteps[idx];
    const int extra = static_cast<int>((static_cast<uint64_t>(base) * (jitter % 21)) / 100);
    return base + extra;
}

fs::path FindPackagedModeldIn(const fs::path& dir)
{
    const fs::path cands[] = {
        dir / MODELD_FILE_NAME,
        dir / "libexec" / MODELD_FILE_NAME,
        dir.parent_path() / "libexec" / MODELD_FILE_NAME,
        dir.parent_path() / "bin" / MODELD_FILE_NAME,
    };
    for (const auto& c : cands) {
        if (!c.empty() && fs::exists(c)) return c;
    }
    return {};
}

fs::path FindPackagedModeld(const fs::path& override_path)
{
    if (!override_path.empty()) {
        if (fs::exists(override_path)) return override_path;
        return {};
    }
    return FindPackagedModeldIn(SelfExeDir());
}

void SetManagedSupervisor(HelperSupervisor* p)
{
    g_managed = p;
}

HelperStatus SnapshotManagedHelper()
{
    if (!g_managed) return {};
    return g_managed->Snapshot();
}

HelperSupervisor::HelperSupervisor(HelperLaunchConfig cfg, std::function<bool()> shutdown)
    : m_cfg(std::move(cfg)), m_shutdown(std::move(shutdown))
{
    const fs::path requested = m_cfg.rpc_socket;
    m_cfg.rpc_socket = UnixRpcListenPath(requested);
    if (m_cfg.rpc_socket != requested) {
        LogPrintf("model helper: unix RPC path %s is not a private sun_path; using %s\n",
                  fs::PathToString(requested), fs::PathToString(m_cfg.rpc_socket));
    }
    m_st.enabled = true;
    m_st.state = HelperState::STARTING;
}

HelperSupervisor::~HelperSupervisor()
{
    Stop();
}

HelperStatus HelperSupervisor::Snapshot() const
{
    std::lock_guard<std::mutex> lock(m_mu);
    return m_st;
}

void HelperSupervisor::ClearHostBit()
{
    {
        std::lock_guard<std::mutex> lock(m_mu);
        m_st.advertised_host = false;
        m_st.public_host_reachable = false;
    }
    SetNodeModelHostAdvertised(false);
}

void HelperSupervisor::PollAndSyncHostBit()
{
    UniValue result;
    std::string err;
    UniValue params(UniValue::VARR);
    HelperStatus info;
    const bool ok = CallUnixRpc(m_cfg.rpc_socket, "getmodelnetworkinfo", params, result, err, &m_stop);
    if (ok) ApplyHelperNetworkInfo(info, result);
    {
        std::lock_guard<std::mutex> lock(m_mu);
        if (ok) {
            m_st.advertised_host = info.advertised_host;
            m_st.public_host_reachable = info.public_host_reachable;
        } else {
            m_st.advertised_host = false;
            m_st.public_host_reachable = false;
        }
    }
    SetNodeModelHostAdvertised(ok && info.advertised_host);
}

bool HelperSupervisor::WaitReady(int timeout_ms, std::string& err)
{
    const int step = 100;
    for (int waited = 0; waited < timeout_ms; waited += step) {
        if (m_stop.load()) {
            err = "stopped";
            return false;
        }
        if (SocketReady(m_cfg.rpc_socket, err, &m_stop)) return true;
        std::this_thread::sleep_for(std::chrono::milliseconds(step));
    }
    if (err.empty()) err = "helper unix RPC not ready";
    return false;
}

void HelperSupervisor::LogHelperLine(std::string line)
{
    static constexpr size_t MAX_LINE{1000};
    static constexpr size_t KEEP_LINES{3};
    if (line.size() > MAX_LINE) line.resize(MAX_LINE);
    if (line.empty()) return;
    LogPrintf("model helper: %s\n", line);
    std::cerr << line << std::endl;
    std::lock_guard<std::mutex> lock(m_log_mu);
    m_last_lines.push_back(std::move(line));
    if (m_last_lines.size() > KEEP_LINES) m_last_lines.pop_front();
}

std::string HelperSupervisor::LastHelperLines()
{
    std::lock_guard<std::mutex> lock(m_log_mu);
    return util::Join(m_last_lines, std::string{"; "});
}

#ifdef WIN32
void HelperSupervisor::StartHelperLogWin(void* read_handle)
{
    {
        std::lock_guard<std::mutex> lock(m_log_mu);
        m_last_lines.clear();
    }
    m_log_stop.store(false);
    m_log_thread = std::thread([this, read_handle] {
        HANDLE h = static_cast<HANDLE>(read_handle);
        std::string pending;
        char buf[1024];
        while (true) {
            const bool last_pass = m_log_stop.load();
            DWORD avail = 0;
            if (!PeekNamedPipe(h, nullptr, 0, nullptr, &avail, nullptr)) {
                break;
            }
            if (avail == 0) {
                if (last_pass) break;
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
                continue;
            }
            DWORD n = 0;
            const DWORD want = avail < sizeof(buf) ? avail : static_cast<DWORD>(sizeof(buf));
            if (!ReadFile(h, buf, want, &n, nullptr) || n == 0) break;
            pending.append(buf, static_cast<size_t>(n));
            size_t end;
            while ((end = pending.find('\n')) != std::string::npos) {
                std::string line = pending.substr(0, end);
                if (!line.empty() && line.back() == '\r') line.pop_back();
                LogHelperLine(std::move(line));
                pending.erase(0, end + 1);
            }
            if (pending.size() > sizeof(buf)) {
                LogHelperLine(std::move(pending));
                pending.clear();
            }
        }
        if (!pending.empty() && pending.back() == '\r') pending.pop_back();
        LogHelperLine(std::move(pending));
        CloseHandle(h);
    });
}
#else
void HelperSupervisor::StartHelperLog(int fd)
{
    {
        std::lock_guard<std::mutex> lock(m_log_mu);
        m_last_lines.clear();
    }
    m_log_stop.store(false);
    m_log_thread = std::thread([this, fd] {
        std::string pending;
        char buf[1024];
        while (true) {
            // Do not wait for end of file alone: a process the helper started
            // can hold the pipe open after the helper is gone.
            const bool last_pass = m_log_stop.load();
            pollfd p{fd, POLLIN, 0};
            const int ready = ::poll(&p, 1, last_pass ? 0 : 100);
            if (ready < 0 && errno == EINTR) continue;
            if (ready < 0) break;
            if (ready == 0) {
                if (last_pass) break;
                continue;
            }
            const ssize_t n = ::read(fd, buf, sizeof(buf));
            if (n < 0 && errno == EINTR) continue;
            if (n <= 0) break;
            pending.append(buf, static_cast<size_t>(n));
            size_t end;
            while ((end = pending.find('\n')) != std::string::npos) {
                LogHelperLine(pending.substr(0, end));
                pending.erase(0, end + 1);
            }
            if (pending.size() > sizeof(buf)) {
                LogHelperLine(std::move(pending));
                pending.clear();
            }
        }
        LogHelperLine(std::move(pending));
        ::close(fd);
    });
}
#endif

void HelperSupervisor::FinishHelperLog()
{
    m_log_stop.store(true);
    if (m_log_thread.joinable()) m_log_thread.join();
}

bool HelperSupervisor::SpawnLocked(std::string& err)
{
#ifndef WIN32
    if (m_cfg.helper_exe.empty()) {
        err = "btx-modeld not found next to btxd";
        return false;
    }
    if (!fs::exists(m_cfg.helper_exe)) {
        err = "btx-modeld missing: " + fs::PathToString(m_cfg.helper_exe);
        return false;
    }
    fs::create_directories(m_cfg.modeldir);
    fs::create_directories(m_cfg.rpc_socket.parent_path());
#ifndef WIN32
    if (!m_cfg.modeldir.empty()) ::chmod(fs::PathToString(m_cfg.modeldir).c_str(), 0700);
    if (!m_cfg.rpc_socket.parent_path().empty()) {
        ::chmod(fs::PathToString(m_cfg.rpc_socket.parent_path()).c_str(), 0700);
    }
#endif
    std::string sock_err;
    if (!SocketReady(m_cfg.rpc_socket, sock_err, &m_stop)) {
        if (m_stop.load()) return false;
        std::error_code rec;
        std::filesystem::remove(m_cfg.rpc_socket, rec);
    } else {
        err = "socket already live";
        return false;
    }

    const auto argv_s = BuildHelperArgv(m_cfg);
    if (ArgvContainsWalletMaterial(argv_s)) {
        err = "refusing to spawn helper with wallet material in argv";
        return false;
    }
    auto env_s = SanitizeHelperEnv(environ);
    // The helper exits if this process dies, so a crash does not leave it
    // holding the model port. A manually started btx-modeld does not set this.
    env_s.emplace_back("BTX_HELPER_PARENT_WATCH=1");
    std::vector<char*> argv;
    std::vector<char*> envp;
    argv.reserve(argv_s.size() + 1);
    for (const auto& a : argv_s) argv.push_back(const_cast<char*>(a.c_str()));
    argv.push_back(nullptr);
    envp.reserve(env_s.size() + 1);
    for (const auto& e : env_s) envp.push_back(const_cast<char*>(e.c_str()));
    envp.push_back(nullptr);

    posix_spawn_file_actions_t actions;
    if (posix_spawn_file_actions_init(&actions) != 0) {
        err = "posix_spawn_file_actions_init";
        return false;
    }
    // The helper reports why it cannot start, or cannot listen, on stderr.
    FinishHelperLog();
    int log_pipe[2]{-1, -1};
    if (::pipe(log_pipe) != 0) {
        posix_spawn_file_actions_destroy(&actions);
        err = std::string{"pipe: "} + std::strerror(errno);
        return false;
    }
    ::fcntl(log_pipe[0], F_SETFD, FD_CLOEXEC);
    ::fcntl(log_pipe[1], F_SETFD, FD_CLOEXEC);
    const auto close_log_pipe = [&] {
        ::close(log_pipe[0]);
        ::close(log_pipe[1]);
    };
    if (posix_spawn_file_actions_adddup2(&actions, log_pipe[1], STDERR_FILENO) != 0) {
        posix_spawn_file_actions_destroy(&actions);
        close_log_pipe();
        err = "posix_spawn_file_actions_adddup2";
        return false;
    }
    posix_spawnattr_t* attrp{nullptr};
#if defined(__GLIBC__) && (__GLIBC__ > 2 || (__GLIBC__ == 2 && __GLIBC_MINOR__ >= 34))
    // Do not leak btxd's descriptors (P2P/RPC listen sockets, datadir locks,
    // log files) into the helper. A leaked listen socket outlives a crashed
    // btxd in the orphaned helper and blocks btxd from binding on restart.
    // This file action closes descriptors in the child only.
    if (posix_spawn_file_actions_addclosefrom_np(&actions, 3) != 0) {
        posix_spawn_file_actions_destroy(&actions);
        close_log_pipe();
        err = "posix_spawn_file_actions_addclosefrom_np";
        return false;
    }
#elif defined(__APPLE__)
    // The macOS 26 SDK declares addinherit_np and does not declare
    // posix_spawn_file_actions_addclosefrom_np, so that call does not compile.
    // POSIX_SPAWN_CLOEXEC_DEFAULT closes every descriptor that no file action
    // names, so name 0 and 1. The dup2 above names 2.
    posix_spawnattr_t attr;
    if (posix_spawnattr_init(&attr) != 0) {
        posix_spawn_file_actions_destroy(&actions);
        close_log_pipe();
        err = "posix_spawnattr_init";
        return false;
    }
    attrp = &attr;
    if (posix_spawnattr_setflags(&attr, POSIX_SPAWN_CLOEXEC_DEFAULT) != 0 ||
        posix_spawn_file_actions_addinherit_np(&actions, STDIN_FILENO) != 0 ||
        posix_spawn_file_actions_addinherit_np(&actions, STDOUT_FILENO) != 0) {
        posix_spawnattr_destroy(&attr);
        posix_spawn_file_actions_destroy(&actions);
        close_log_pipe();
        err = "posix_spawn CLOEXEC_DEFAULT";
        return false;
    }
#endif
    pid_t pid = -1;
    const int rc = posix_spawn(&pid, fs::PathToString(m_cfg.helper_exe).c_str(), &actions, attrp, argv.data(), envp.data());
    if (attrp) posix_spawnattr_destroy(attrp);
    posix_spawn_file_actions_destroy(&actions);
    if (rc != 0) {
        close_log_pipe();
        err = std::strerror(rc);
        return false;
    }
    ::close(log_pipe[1]);
    StartHelperLog(log_pipe[0]);
#if defined(__linux__) && defined(SYS_pidfd_open) && defined(SYS_pidfd_send_signal)
    // The supervisor is the child's sole waiter. Its PID cannot be reused
    // before that wait, including if the child exits during this call.
    m_pidfd = static_cast<int>(::syscall(SYS_pidfd_open, pid, 0));
#endif
    m_pid = pid;
    m_st.pid = pid;
    m_st.managed_by_btxd = true;
    m_st.state = HelperState::STARTING;
    return true;
#else
    if (m_cfg.helper_exe.empty()) {
        err = "btx-modeld not found next to btxd";
        return false;
    }
    if (!fs::exists(m_cfg.helper_exe)) {
        err = "btx-modeld missing: " + fs::PathToString(m_cfg.helper_exe);
        return false;
    }
    fs::create_directories(m_cfg.modeldir);
    fs::create_directories(m_cfg.rpc_socket.parent_path());
    std::string sock_err;
    if (!SocketReady(m_cfg.rpc_socket, sock_err, &m_stop)) {
        if (m_stop.load()) return false;
        std::error_code rec;
        std::filesystem::remove(m_cfg.rpc_socket, rec);
    } else {
        err = "socket already live";
        return false;
    }

    const auto argv_s = BuildHelperArgv(m_cfg);
    if (ArgvContainsWalletMaterial(argv_s)) {
        err = "refusing to spawn helper with wallet material in argv";
        return false;
    }
    std::wstring cmdline;
    for (size_t i = 0; i < argv_s.size(); ++i) {
        if (i > 0) cmdline.push_back(L' ');
        cmdline += QuoteWindowsArg(Utf8ToWide(argv_s[i]));
    }
    std::vector<wchar_t> cmd_buf(cmdline.begin(), cmdline.end());
    cmd_buf.push_back(L'\0');
    auto env_block = BuildSanitizedWindowsEnvBlock();

    FinishHelperLog();
    SECURITY_ATTRIBUTES pipe_sa{};
    pipe_sa.nLength = sizeof(pipe_sa);
    pipe_sa.bInheritHandle = TRUE;
    HANDLE log_read = nullptr;
    HANDLE log_write = nullptr;
    if (!CreatePipe(&log_read, &log_write, &pipe_sa, 0)) {
        err = strprintf("CreatePipe failed (%lu)", static_cast<unsigned long>(GetLastError()));
        return false;
    }
    SetHandleInformation(log_read, HANDLE_FLAG_INHERIT, 0);

    HANDLE nul_in = CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &pipe_sa, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    HANDLE nul_out = CreateFileW(L"NUL", GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, &pipe_sa, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);

    // Job object with KILL_ON_JOB_CLOSE ensures btx-modeld.exe never survives
    // a crashed btxd.exe (Windows equivalent of Linux PR_SET_PDEATHSIG).
    HANDLE job = CreateJobObjectW(nullptr, nullptr);
    if (job) {
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION jeli{};
        jeli.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        if (!SetInformationJobObject(job, JobObjectExtendedLimitInformation, &jeli, sizeof(jeli))) {
            CloseHandle(job);
            job = nullptr;
        }
    }

    STARTUPINFOEXW si{};
    si.StartupInfo.cb = sizeof(si);
    si.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
    const bool has_nul_in = (nul_in && nul_in != INVALID_HANDLE_VALUE);
    const bool has_nul_out = (nul_out && nul_out != INVALID_HANDLE_VALUE);
    si.StartupInfo.hStdInput = has_nul_in ? nul_in : GetStdHandle(STD_INPUT_HANDLE);
    si.StartupInfo.hStdOutput = has_nul_out ? nul_out : log_write;
    si.StartupInfo.hStdError = log_write;

    // Explicitly limit inherited handles to only the helper's stdio handles so
    // btxd sockets, debug.log, and atomic-write temp files never leak into btx-modeld.exe.
    std::vector<HANDLE> allowed_handles;
    allowed_handles.reserve(3);
    allowed_handles.push_back(log_write);
    if (has_nul_in) allowed_handles.push_back(nul_in);
    if (has_nul_out) allowed_handles.push_back(nul_out);

    SIZE_T attr_size = 0;
    InitializeProcThreadAttributeList(nullptr, 1, 0, &attr_size);
    std::vector<unsigned char> attr_buf(attr_size);
    bool attr_initialized = false;
    bool attr_configured = false;
    if (attr_size > 0) {
        si.lpAttributeList = reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attr_buf.data());
        attr_initialized = InitializeProcThreadAttributeList(si.lpAttributeList, 1, 0, &attr_size) != 0;
        if (attr_initialized) {
            attr_configured = UpdateProcThreadAttribute(
                si.lpAttributeList,
                0,
                PROC_THREAD_ATTRIBUTE_HANDLE_LIST,
                allowed_handles.data(),
                allowed_handles.size() * sizeof(HANDLE),
                nullptr,
                nullptr) != 0;
        }
    }

    PROCESS_INFORMATION pi{};
    const std::wstring exe_w = m_cfg.helper_exe.wstring();
    const DWORD create_flags = CREATE_NO_WINDOW | CREATE_UNICODE_ENVIRONMENT |
                               (attr_configured ? EXTENDED_STARTUPINFO_PRESENT : 0) |
                               (job ? CREATE_SUSPENDED : 0);
    const BOOL ok = CreateProcessW(
        exe_w.c_str(),
        cmd_buf.data(),
        nullptr,
        nullptr,
        TRUE,
        create_flags,
        env_block.data(),
        nullptr,
        attr_configured ? &si.StartupInfo : reinterpret_cast<LPSTARTUPINFOW>(&si.StartupInfo),
        &pi);
    const DWORD last_err = ok ? 0 : GetLastError();
    if (attr_initialized) DeleteProcThreadAttributeList(si.lpAttributeList);
    if (nul_in && nul_in != INVALID_HANDLE_VALUE) CloseHandle(nul_in);
    if (nul_out && nul_out != INVALID_HANDLE_VALUE) CloseHandle(nul_out);
    CloseHandle(log_write);
    if (!ok) {
        CloseHandle(log_read);
        if (job) CloseHandle(job);
        err = strprintf("CreateProcessW failed (%lu)", static_cast<unsigned long>(last_err));
        return false;
    }
    if (job) {
        if (!AssignProcessToJobObject(job, pi.hProcess)) {
            // Nested job objects on older Windows or CI sandboxes may disallow
            // assignment; keep running the child rather than failing startup.
            CloseHandle(job);
            job = nullptr;
        }
        ResumeThread(pi.hThread);
    }
    CloseHandle(pi.hThread);
    StartHelperLogWin(log_read);
    m_process_handle = pi.hProcess;
    m_job_handle = job;
    m_pid = static_cast<int64_t>(pi.dwProcessId);
    m_st.pid = m_pid;
    m_st.managed_by_btxd = true;
    m_st.state = HelperState::STARTING;
    return true;
#endif
}

void HelperSupervisor::ClearChildLocked()
{
#ifdef WIN32
    if (m_process_handle) {
        CloseHandle(static_cast<HANDLE>(m_process_handle));
        m_process_handle = nullptr;
    }
    if (m_job_handle) {
        CloseHandle(static_cast<HANDLE>(m_job_handle));
        m_job_handle = nullptr;
    }
#elif defined(__linux__)
    if (m_pidfd >= 0) ::close(m_pidfd);
    m_pidfd = -1;
#endif
    m_pid = -1;
    m_st.pid = -1;
}

void HelperSupervisor::RequestStopOwned()
{
#ifndef WIN32
    pid_t pid;
    {
        std::lock_guard<std::mutex> lock(m_mu);
        pid = m_pid;
    }
    if (pid <= 0) return;

    const auto wait_child = [&](int options) {
        int status = 0;
        pid_t waited;
        do {
            waited = ::waitpid(pid, &status, options);
        } while (waited < 0 && errno == EINTR);
        if (waited == pid || (waited < 0 && errno == ECHILD)) {
            std::lock_guard<std::mutex> lock(m_mu);
            ClearChildLocked();
        }
        return waited;
    };
    const auto signal_child = [&](int signal) {
#if defined(__linux__) && defined(SYS_pidfd_open) && defined(SYS_pidfd_send_signal)
        if (m_pidfd >= 0) {
            const auto result = ::syscall(SYS_pidfd_send_signal, m_pidfd, signal, nullptr, 0);
            if (result == 0 || errno != ENOSYS) return static_cast<int>(result);
        }
#endif
        // Stop() has joined the only other waiter. Confirm a live direct
        // child before signalling by PID on macOS and older Linux kernels.
        if (wait_child(WNOHANG) != 0) {
            errno = ESRCH;
            return -1;
        }
        return ::kill(pid, signal);
    };

    if (wait_child(WNOHANG) != 0) return;
    UniValue ignore;
    std::string err;
    UniValue params(UniValue::VARR);
    (void)CallUnixRpc(m_cfg.rpc_socket, "stop", params, ignore, err, nullptr, /*reply_timeout_ms=*/1000, /*check_peer=*/true, pid);
    if (signal_child(SIGTERM) != 0 && errno != ESRCH) {
        LogPrintf("model helper: SIGTERM pid=%d failed (%s)\n", static_cast<int>(pid), std::strerror(errno));
    }
    for (int i = 0; i < 50; ++i) {
        if (wait_child(WNOHANG) != 0) return;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    if (signal_child(SIGKILL) != 0 && errno != ESRCH) {
        LogPrintf("model helper: SIGKILL pid=%d failed (%s)\n", static_cast<int>(pid), std::strerror(errno));
    }
    (void)wait_child(0);
#else
    int64_t pid = -1;
    HANDLE proc = nullptr;
    {
        std::lock_guard<std::mutex> lock(m_mu);
        pid = m_pid;
        proc = static_cast<HANDLE>(m_process_handle);
    }
    if (pid <= 0 || !proc) return;
    if (WaitForSingleObject(proc, 0) == WAIT_OBJECT_0) {
        std::lock_guard<std::mutex> lock(m_mu);
        ClearChildLocked();
        return;
    }
    UniValue ignore;
    std::string err;
    UniValue params(UniValue::VARR);
    (void)CallUnixRpc(m_cfg.rpc_socket, "stop", params, ignore, err, nullptr, /*reply_timeout_ms=*/1000, /*check_peer=*/true, pid);
    if (WaitForSingleObject(proc, 5000) != WAIT_OBJECT_0) {
        if (!TerminateProcess(proc, 1)) {
            LogPrintf("model helper: TerminateProcess pid=%lld failed (%lu)\n",
                      static_cast<long long>(pid), static_cast<unsigned long>(GetLastError()));
        }
        WaitForSingleObject(proc, 2000);
    }
    std::lock_guard<std::mutex> lock(m_mu);
    ClearChildLocked();
#endif
}

void HelperSupervisor::Loop()
{
    int fails = 0;
    int poll_div = 0;
    while (!m_stop.load()) {
        if (m_shutdown && m_shutdown()) break;
        if (m_cfg.external_socket) {
            std::string err;
            UniValue result;
            UniValue params(UniValue::VARR);
            const bool ok = CallUnixRpc(m_cfg.rpc_socket, "getmodelnetworkinfo", params, result, err, &m_stop);
            HelperStatus info;
            if (ok) ApplyHelperNetworkInfo(info, result);
            {
                std::lock_guard<std::mutex> lock(m_mu);
                m_st.managed_by_btxd = false;
                m_st.pid = -1;
                m_st.state = ok ? HelperState::READY : HelperState::DEGRADED;
                m_st.error = ok ? std::string{} : err;
                m_st.advertised_host = ok && info.advertised_host;
                m_st.public_host_reachable = ok && info.public_host_reachable;
            }
            SetNodeModelHostAdvertised(ok && info.advertised_host);
            for (int i = 0; i < 20 && !m_stop.load(); ++i) {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
            continue;
        }

#ifndef WIN32
        pid_t pid = -1;
        {
            std::lock_guard<std::mutex> lock(m_mu);
            pid = m_pid;
        }
        if (pid > 0) {
            int status = 0;
            const pid_t w = waitpid(pid, &status, WNOHANG);
            if (w == pid || (w < 0 && errno == ECHILD)) {
                bool died = false;
                FinishHelperLog();
                std::string reason = "helper exited";
                if (w == pid && WIFEXITED(status)) reason += strprintf(" with code %d", WEXITSTATUS(status));
                if (w == pid && WIFSIGNALED(status)) reason += strprintf(" on signal %d", WTERMSIG(status));
                if (const std::string lines = LastHelperLines(); !lines.empty()) reason += ": " + lines;
                {
                    std::lock_guard<std::mutex> lock(m_mu);
                    if (m_pid == pid) {
                        ClearChildLocked();
                        m_st.state = HelperState::FAILED_RETRYING;
                        ++m_st.restart_count;
                        m_st.error = reason;
                        m_st.advertised_host = false;
                        m_st.public_host_reachable = false;
                        died = true;
                    }
                    fails = m_st.restart_count;
                }
                if (died) SetNodeModelHostAdvertised(false);
            }
        }
#else
        int64_t pid = -1;
        HANDLE proc = nullptr;
        {
            std::lock_guard<std::mutex> lock(m_mu);
            pid = m_pid;
            proc = static_cast<HANDLE>(m_process_handle);
        }
        if (pid > 0 && proc) {
            const DWORD w = WaitForSingleObject(proc, 0);
            if (w == WAIT_OBJECT_0 || w == WAIT_FAILED) {
                DWORD exit_code = 0;
                const bool have_code = (w == WAIT_OBJECT_0) && GetExitCodeProcess(proc, &exit_code);
                bool died = false;
                FinishHelperLog();
                std::string reason = "helper exited";
                if (have_code) reason += strprintf(" with code %lu", static_cast<unsigned long>(exit_code));
                if (const std::string lines = LastHelperLines(); !lines.empty()) reason += ": " + lines;
                {
                    std::lock_guard<std::mutex> lock(m_mu);
                    if (m_pid == pid) {
                        ClearChildLocked();
                        m_st.state = HelperState::FAILED_RETRYING;
                        ++m_st.restart_count;
                        m_st.error = reason;
                        m_st.advertised_host = false;
                        m_st.public_host_reachable = false;
                        died = true;
                    }
                    fails = m_st.restart_count;
                }
                if (died) SetNodeModelHostAdvertised(false);
            }
        }
#endif

        bool need_spawn = false;
        {
            std::lock_guard<std::mutex> lock(m_mu);
            need_spawn = m_pid <= 0 && !m_cfg.external_socket && !m_cfg.helper_exe.empty() &&
                         !m_cfg.helper_explicitly_missing;
        }
        if (m_cfg.helper_explicitly_missing || m_cfg.helper_exe.empty()) {
            {
                std::lock_guard<std::mutex> lock(m_mu);
                m_st.state = HelperState::FAILED_RETRYING;
                m_st.managed_by_btxd = true;
                if (m_st.error.empty()) m_st.error = "btx-modeld not found next to btxd";
                m_st.advertised_host = false;
                m_st.public_host_reachable = false;
            }
            SetNodeModelHostAdvertised(false);
        } else if (need_spawn && !m_stop.load()) {
            std::string sock_err;
            if (SocketReady(m_cfg.rpc_socket, sock_err, &m_stop)) {
                // START-15: a live socket means an already-running helper. Do not
                // spawn a duplicate. Do not SIGTERM it on our shutdown (unmanaged).
                {
                    std::lock_guard<std::mutex> lock(m_mu);
                    m_st.state = HelperState::READY;
                    m_st.managed_by_btxd = false;
                    m_st.error.clear();
                    fails = 0;
                }
                PollAndSyncHostBit();
            } else {
                std::string err;
                bool spawned = false;
                {
                    std::lock_guard<std::mutex> lock(m_mu);
                    if (m_stop.load()) break;
                    m_st.state = HelperState::STARTING;
                    spawned = SpawnLocked(err);
                    if (!spawned) {
                        m_st.state = HelperState::FAILED_RETRYING;
                        m_st.error = err;
                    }
                }
                if (spawned) {
                    std::string ready_err;
                    if (WaitReady(15000, ready_err)) {
                        {
                            std::lock_guard<std::mutex> lock(m_mu);
                            m_st.state = HelperState::READY;
                            m_st.error.clear();
                            fails = 0;
                        }
                        PollAndSyncHostBit();
                    } else {
                        LogPrintf("model helper: started but RPC not ready (%s); monetary node continues\n", ready_err);
                        {
                            std::lock_guard<std::mutex> lock(m_mu);
                            m_st.state = HelperState::DEGRADED;
                            m_st.error = ready_err;
                            m_st.advertised_host = false;
                            m_st.public_host_reachable = false;
                        }
                        SetNodeModelHostAdvertised(false);
                    }
                } else {
                    LogPrintf("model helper: spawn failed (%s); monetary node continues\n", err);
                    SetNodeModelHostAdvertised(false);
                    const int wait_ms = NextBackoffMs(fails, static_cast<uint32_t>(fails + 1) * 1103515245u + 12345u);
                    ++fails;
                    for (int slept = 0; slept < wait_ms && !m_stop.load(); slept += 100) {
                        std::this_thread::sleep_for(std::chrono::milliseconds(100));
                    }
                    continue;
                }
            }
        } else if (!m_stop.load()) {
            if (++poll_div >= 5) {
                poll_div = 0;
                HelperState st = HelperState::DISABLED;
                {
                    std::lock_guard<std::mutex> lock(m_mu);
                    st = m_st.state;
                }
                if (st == HelperState::READY) PollAndSyncHostBit();
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}

bool HelperSupervisor::Start(std::string& err)
{
    if (m_cfg.external_socket) {
        std::lock_guard<std::mutex> lock(m_mu);
        m_st.managed_by_btxd = false;
        m_st.state = HelperState::STARTING;
    } else if (m_cfg.helper_explicitly_missing || m_cfg.helper_exe.empty()) {
        err = "btx-modeld not found next to btxd";
        std::lock_guard<std::mutex> lock(m_mu);
        m_st.state = HelperState::FAILED_RETRYING;
        m_st.error = err;
        m_st.managed_by_btxd = true;
        if (m_cfg.required) return false;
        LogPrintf("model helper: %s; monetary node continues\n", err);
        // START-03: never start a spawn loop that could pick up a packaged substitute.
        return true;
    }
    if (const std::string sock = fs::PathToString(m_cfg.rpc_socket);
        !m_cfg.external_socket && sock.size() >= sizeof(sockaddr_un::sun_path)) {
        // UnixRpcListenPath() found no short private directory. The helper
        // could never bind this path, so do not start a loop that respawns
        // it every 15 seconds.
        err = strprintf("helper socket path %s is %u bytes, over the %u-byte limit; use a shorter -datadir or -modelrpcsocket",
                        sock, sock.size(), sizeof(sockaddr_un::sun_path) - 1);
        std::lock_guard<std::mutex> lock(m_mu);
        m_st.state = HelperState::FAILED_RETRYING;
        m_st.error = err;
        m_st.managed_by_btxd = true;
        if (m_cfg.required) return false;
        LogPrintf("model helper: %s; monetary node continues\n", err);
        return true;
    }
    m_stop.store(false);
    m_thread = std::thread([this] { Loop(); });
    if (m_cfg.required) {
        if (!WaitReady(20000, err)) {
            if (const std::string lines = LastHelperLines(); !lines.empty()) err += ": " + lines;
            std::lock_guard<std::mutex> lock(m_mu);
            m_st.state = HelperState::FAILED_RETRYING;
            m_st.error = err;
            return false;
        }
    }
    return true;
}

void HelperSupervisor::Stop()
{
    m_stop.store(true);
    // The loop may be finishing a spawn or reaping a child. Join it before
    // deciding which child to stop so only one thread can reap that PID.
    if (m_thread.joinable()) m_thread.join();
    bool owned = false;
    {
        std::lock_guard<std::mutex> lock(m_mu);
        owned = m_st.managed_by_btxd && m_pid > 0;
    }
    if (owned) {
        RequestStopOwned();
    }
    FinishHelperLog();
    {
        std::lock_guard<std::mutex> lock(m_mu);
        m_st.state = HelperState::DISABLED;
        m_st.enabled = false;
    }
    ClearHostBit();
}

} // namespace modelnet
