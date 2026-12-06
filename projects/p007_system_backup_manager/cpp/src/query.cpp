#include "app.hpp"

std::vector<std::string> list_snapshots(Vault &vault,
                                        const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 3) {
        out.push_back(ERR_ARGS);
        return out;
    }
    Volume *vol = vault.find(tokens[1]);
    if (vol == NULL) {
        out.push_back(ERR_NOTFOUND);
        return out;
    }
    long long limit = 0;
    int cap = 0;
    bool parsed = valid_int(tokens[2], limit);
    if (!parsed || !clamp_limit(limit, cap)) {
        out.push_back(ERR_RANGE);
        return out;
    }
    std::pair<long long, long long> sums = vol->totals();
    out.push_back("LIST " + tokens[1] + " n=" + std::to_string(vol->snaps.size()) +
                  " total=" + std::to_string(sums.first) +
                  " stored=" + std::to_string(sums.second));
    std::vector<Snapshot> shown = select_recent(*vol, cap);
    for (std::size_t i = 0; i < shown.size(); ++i) {
        const Snapshot &snap = shown[i];
        out.push_back("  S" + std::to_string(snap.sid) + " kind=" + snap.kind +
                      " label=" + snap.label() +
                      " stored=" + std::to_string(snap.stored) +
                      " saving=" + std::to_string(snap.savings()));
    }
    if (shown.size() < vol->snaps.size()) {
        long long more = static_cast<long long>(vol->snaps.size() - shown.size());
        out.push_back("  ... " + std::to_string(more) + " more");
    }
    return out;
}

std::vector<std::string> restore_simulation(Vault &vault,
                                            const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 3) {
        out.push_back(ERR_ARGS);
        return out;
    }
    Volume *vol = vault.find(tokens[1]);
    if (vol == NULL) {
        out.push_back(ERR_NOTFOUND);
        return out;
    }
    long long value = 0;
    if (!valid_int(tokens[2], value)) {
        out.push_back(ERR_SNAP);
        return out;
    }
    if (value < 1 || value > static_cast<long long>(vol->snaps.size())) {
        out.push_back(ERR_SNAP);
        return out;
    }
    int sid = static_cast<int>(value);
    const Snapshot &snap = vol->snaps[static_cast<std::size_t>(sid - 1)];
    long long cost = restore_cost(vol->snaps, sid);
    long long ck = checksum(cost, snap.logical);
    int ok = 0;
    if (snap.stored > 0 || snap.kind == "full") {
        ok = 1;
    }
    out.push_back("RESTORE " + tokens[1] + " S" + std::to_string(sid) +
                  " cost=" + std::to_string(cost) + " kind=" + snap.kind +
                  " ok=" + std::to_string(ok) + " ck=" + std::to_string(ck));
    return out;
}
