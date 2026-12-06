#include "app.hpp"

Snapshot capture(Volume &vol, const std::string &kind, long long items,
                 bool explicit_capture) {
    int ratio = vol.ratio();
    long long logical = items;
    long long stored = stored_bytes(logical, ratio);
    int parent = static_cast<int>(vol.snaps.size()) - 1;
    int sid = static_cast<int>(vol.snaps.size()) + 1;
    std::string origin = explicit_capture ? "SNAP" : "BACKUP";
    Snapshot snap(sid, kind, items, logical, stored, parent, origin);
    vol.snaps.push_back(snap);
    return snap;
}

std::vector<std::string> create_volume(Vault &vault, History &history,
                                       const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 4) {
        out.push_back(ERR_ARGS);
        return out;
    }
    const std::string &name = tokens[1];
    if (!valid_name(name)) {
        out.push_back(ERR_RANGE);
        return out;
    }
    long long size = 0;
    if (!valid_int(tokens[2], size) || !in_size_range(size)) {
        out.push_back(ERR_RANGE);
        return out;
    }
    long long comp = 0;
    if (!valid_int(tokens[3], comp) || (comp != 0 && comp != 1)) {
        out.push_back(ERR_RANGE);
        return out;
    }
    if (vault.find_name(name) != NULL) {
        out.push_back(ERR_DUP);
        return out;
    }
    std::string vid = vault.alloc_vid();
    Volume vol(vid, name, size, static_cast<int>(comp));
    vault.volumes.push_back(vol);
    history.record(HistoryEntry("CREATE", vid, 0));
    long long gain = compression_gain(size, vol.ratio());
    out.push_back("CREATE " + vid + " name=" + name + " size=" + std::to_string(size) +
                  " comp=" + std::to_string(comp) + " gain=" + std::to_string(gain));
    return out;
}

std::vector<std::string> take_backup(Vault &vault, History &history,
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
    long long items = 0;
    if (!valid_int(tokens[2], items) || items > MAX_ITEMS) {
        out.push_back(ERR_RANGE);
        return out;
    }
    std::string kind = "incr";
    if (vol->snaps.empty()) {
        kind = "full";
    }
    Snapshot snap = capture(*vol, kind, items, false);
    history.record(HistoryEntry("BACKUP", tokens[1], snap.sid));
    out.push_back("BACKUP " + tokens[1] + " S" + std::to_string(snap.sid) +
                  " kind=" + kind + " stored=" + std::to_string(snap.stored) +
                  " saving=" + std::to_string(snap.savings()));
    return out;
}

std::vector<std::string> explicit_snap(Vault &vault, History &history,
                                       const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 4) {
        out.push_back(ERR_ARGS);
        return out;
    }
    Volume *vol = vault.find(tokens[1]);
    if (vol == NULL) {
        out.push_back(ERR_NOTFOUND);
        return out;
    }
    std::string kind = tokens[2];
    for (std::size_t i = 0; i < kind.size(); ++i) {
        kind[i] = static_cast<char>(std::tolower(kind[i]));
    }
    if (kind != "full" && kind != "incr") {
        out.push_back(ERR_KIND);
        return out;
    }
    long long items = 0;
    if (!valid_int(tokens[3], items) || items > MAX_ITEMS) {
        out.push_back(ERR_RANGE);
        return out;
    }
    if (kind == "incr" && !vol->has_full()) {
        out.push_back(ERR_STATE);
        return out;
    }
    Snapshot snap = capture(*vol, kind, items, true);
    HistoryEntry entry("SNAP", tokens[1], snap.sid);
    entry.kind = kind;
    entry.items = items;
    history.record(entry);
    out.push_back("SNAP " + tokens[1] + " S" + std::to_string(snap.sid) +
                  " kind=" + kind + " stored=" + std::to_string(snap.stored) +
                  " saving=" + std::to_string(snap.savings()));
    return out;
}
