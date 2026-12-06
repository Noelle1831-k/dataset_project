#include "core.hpp"

#include <cstdlib>

namespace backup {

const char *E_ARGS = "ERR ARGS";
const char *E_RANGE = "ERR RANGE";
const char *E_DUP = "ERR DUP";
const char *E_NOTFOUND = "ERR NOTFOUND";
const char *E_KIND = "ERR KIND";
const char *E_STATE = "ERR STATE";
const char *E_SNAP = "ERR SNAP";
const char *E_CMD = "ERR CMD";

namespace {

constexpr size_t HISTORY_CAP = 64;
constexpr size_t MAX_NAME = 24;

std::string to_lower(std::string s) {
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = static_cast<char>(s[i] - 'A' + 'a');
        }
    }
    return s;
}

std::string upper_cmd(const std::string &s) {
    std::string up = s;
    for (size_t i = 0; i < up.size(); i++) {
        if (up[i] >= 'a' && up[i] <= 'z') {
            up[i] = static_cast<char>(up[i] - 'a' + 'A');
        }
    }
    return up;
}

} // namespace

Engine::Engine() : next_vid_(1) {}

std::string Engine::alloc_vid() {
    std::string vid = "V" + std::to_string(next_vid_);
    next_vid_ += 1;
    return vid;
}

Volume *Engine::find(const std::string &vid) {
    if (vid.size() < 2 || (vid[0] != 'V' && vid[0] != 'v')) {
        return nullptr;
    }
    ll num = 0;
    if (!parse_uint(vid.substr(1), num)) {
        return nullptr;
    }
    auto it = volumes_.find(static_cast<int>(num));
    if (it == volumes_.end()) {
        return nullptr;
    }
    return &it->second;
}

Volume *Engine::find_name(const std::string &name) {
    for (auto &entry : volumes_) {
        if (entry.second.name == name) {
            return &entry.second;
        }
    }
    return nullptr;
}

std::vector<const Volume *> Engine::sorted_volumes() const {
    std::vector<const Volume *> list;
    for (const auto &entry : volumes_) {
        list.push_back(&entry.second);
    }
    return list;
}

ll Engine::total_snaps() const {
    ll n = 0;
    for (const auto &entry : volumes_) {
        n += static_cast<ll>(entry.second.snaps.size());
    }
    return n;
}

Snap Engine::capture(Volume &vol, const std::string &kind, ll items) {
    Snap snap;
    snap.sid = static_cast<int>(vol.snaps.size()) + 1;
    snap.kind = kind;
    snap.items = items;
    snap.logical = items;
    snap.stored = stored_bytes(items, vol.ratio());
    snap.parent = static_cast<int>(vol.snaps.size()) - 1;
    snap.origin = "BACKUP";
    vol.snaps.push_back(snap);
    return snap;
}

std::string format_capture(const std::string &cmd, const std::string &vid, const Snap &snap) {
    std::string res = cmd + " " + vid + " S" + std::to_string(snap.sid);
    res += " kind=" + snap.kind;
    res += " stored=" + std::to_string(snap.stored);
    res += " saving=" + std::to_string(snap.savings());
    return res;
}

std::string Engine::handle(const std::string &line) {
    std::vector<std::string> tokens;
    split_tokens(line, tokens);
    if (tokens.empty()) {
        return "";
    }
    std::string cmd = upper_cmd(tokens[0]);
    std::vector<std::string> out;
    if (cmd == "CREATE") {
        do_create(tokens, out);
    } else if (cmd == "BACKUP") {
        do_backup(tokens, out);
    } else if (cmd == "SNAP") {
        do_snap(tokens, out);
    } else if (cmd == "RESTORE") {
        do_restore(tokens, out);
    } else if (cmd == "UNDO") {
        do_undo(tokens, out);
    } else if (cmd == "LIST") {
        do_list(tokens, out);
    } else if (cmd == "STATS") {
        do_stats(tokens, out);
    } else {
        return E_CMD;
    }
    if (out.empty()) {
        return E_ARGS;
    }
    return join_tokens(out);
}

void Engine::do_create(const std::vector<std::string> &t, std::vector<std::string> &out) {
    if (t.size() != 4) {
        out.push_back(E_ARGS);
        return;
    }
    const std::string &name = t[1];
    if (name.size() > MAX_NAME) {
        out.push_back(E_RANGE);
        return;
    }
    ll size = 0;
    if (!parse_uint(t[2], size) || size > MAX_SIZE) {
        out.push_back(E_RANGE);
        return;
    }
    ll comp = 0;
    if (!parse_uint(t[3], comp) || (comp != 0 && comp != 1)) {
        out.push_back(E_RANGE);
        return;
    }
    if (find_name(name) != nullptr) {
        out.push_back(E_DUP);
        return;
    }
    std::string vid = alloc_vid();
    Volume vol;
    vol.vid = vid;
    vol.num = next_vid_ - 1;
    vol.name = name;
    vol.size = size;
    vol.comp = static_cast<int>(comp);
    volumes_[vol.num] = vol;
    history_.push_back({"CREATE", vid, 0});
    while (history_.size() > HISTORY_CAP) {
        history_.erase(history_.begin());
    }
    ll gain = compression_gain(size, vol.ratio());
    out.push_back("CREATE " + vid + " name=" + name + " size=" + std::to_string(size) + " comp=" + std::to_string(comp) + " gain=" + std::to_string(gain));
}

void Engine::do_backup(const std::vector<std::string> &t, std::vector<std::string> &out) {
    if (t.size() != 3) {
        out.push_back(E_ARGS);
        return;
    }
    Volume *vol = find(t[1]);
    if (vol == nullptr) {
        out.push_back(E_NOTFOUND);
        return;
    }
    ll items = 0;
    if (!parse_uint(t[2], items) || items > MAX_ITEMS) {
        out.push_back(E_RANGE);
        return;
    }
    std::string kind = vol->snaps.empty() ? "full" : "incr";
    Snap snap = capture(*vol, kind, items);
    history_.push_back({"BACKUP", vol->vid, snap.sid});
    while (history_.size() > HISTORY_CAP) {
        history_.erase(history_.begin());
    }
    out.push_back(format_capture("BACKUP", vol->vid, snap));
}

void Engine::do_snap(const std::vector<std::string> &t, std::vector<std::string> &out) {
    if (t.size() != 4) {
        out.push_back(E_ARGS);
        return;
    }
    Volume *vol = find(t[1]);
    if (vol == nullptr) {
        out.push_back(E_NOTFOUND);
        return;
    }
    std::string kind = to_lower(t[2]);
    if (kind != "full" && kind != "incr") {
        out.push_back(E_KIND);
        return;
    }
    ll items = 0;
    if (!parse_uint(t[3], items) || items > MAX_ITEMS) {
        out.push_back(E_RANGE);
        return;
    }
    if (kind == "incr" && !vol->has_full()) {
        out.push_back(E_STATE);
        return;
    }
    Snap snap = capture(*vol, kind, items);
    history_.push_back({"SNAP", vol->vid, snap.sid});
    while (history_.size() > HISTORY_CAP) {
        history_.erase(history_.begin());
    }
    out.push_back(format_capture("SNAP", vol->vid, snap));
}

void Engine::do_restore(const std::vector<std::string> &t, std::vector<std::string> &out) {
    if (t.size() != 3) {
        out.push_back(E_ARGS);
        return;
    }
    Volume *vol = find(t[1]);
    if (vol == nullptr) {
        out.push_back(E_NOTFOUND);
        return;
    }
    ll sid = 0;
    if (!parse_uint(t[2], sid) || sid < 1 || sid > static_cast<ll>(vol->snaps.size())) {
        out.push_back(E_SNAP);
        return;
    }
    const Snap &snap = vol->snaps[static_cast<size_t>(sid - 1)];
    ll cost = 0;
    restore_cost(vol->snaps, sid, cost);
    ll ck = checksum(cost, snap.logical);
    int ok = (snap.stored > 0 || snap.kind == "full") ? 1 : 0;
    out.push_back("RESTORE " + vol->vid + " S" + std::to_string(sid) + " cost=" + std::to_string(cost) + " kind=" + snap.kind + " ok=" + std::to_string(ok) + " ck=" + std::to_string(ck));
}

void Engine::do_undo(const std::vector<std::string> &t, std::vector<std::string> &out) {
    if (t.size() != 1) {
        out.push_back(E_ARGS);
        return;
    }
    if (history_.empty()) {
        out.push_back("UNDO empty");
        return;
    }
    UndoRecord rec = history_.back();
    history_.pop_back();
    Volume *vol = find(rec.vid);
    if (vol == nullptr) {
        out.push_back("UNDO failed");
        return;
    }
    if (rec.op == "CREATE") {
        volumes_.erase(vol->num);
        out.push_back("UNDO ok");
    } else if (rec.op == "BACKUP" || rec.op == "SNAP") {
        while (static_cast<int>(vol->snaps.size()) >= rec.sid) {
            vol->snaps.pop_back();
        }
        out.push_back("UNDO ok");
    } else {
        out.push_back("UNDO failed");
    }
}

void Engine::do_list(const std::vector<std::string> &t, std::vector<std::string> &out) {
    if (t.size() != 3) {
        out.push_back(E_ARGS);
        return;
    }
    Volume *vol = find(t[1]);
    if (vol == nullptr) {
        out.push_back(E_NOTFOUND);
        return;
    }
    ll limit = 0;
    if (!parse_uint(t[2], limit)) {
        out.push_back(E_RANGE);
        return;
    }
    ll cap = 0;
    if (limit_clamp(limit, cap) != 0) {
        out.push_back(E_RANGE);
        return;
    }
    ll logical = 0;
    ll stored = 0;
    vol->totals(logical, stored);
    out.push_back("LIST " + vol->vid + " n=" + std::to_string(vol->snaps.size()) + " total=" + std::to_string(logical) + " stored=" + std::to_string(stored));
    ll shown = 0;
    ll idx = static_cast<ll>(vol->snaps.size()) - 1;
    while (idx >= 0 && shown < cap) {
        const Snap &s = vol->snaps[static_cast<size_t>(idx)];
        out.push_back("  S" + std::to_string(s.sid) + " kind=" + s.kind + " label=" + s.label() + " stored=" + std::to_string(s.stored) + " saving=" + std::to_string(s.savings()));
        idx -= 1;
        shown += 1;
    }
    if (shown < static_cast<ll>(vol->snaps.size())) {
        out.push_back("  ... " + std::to_string(static_cast<ll>(vol->snaps.size()) - shown) + " more");
    }
}

void Engine::do_stats(const std::vector<std::string> &t, std::vector<std::string> &out) {
    if (t.size() != 1) {
        out.push_back(E_ARGS);
        return;
    }
    std::vector<const Volume *> vols = sorted_volumes();
    ll logical = 0;
    ll stored = 0;
    const Volume *best = rank_best(vols);
    for (const Volume *v : vols) {
        ll l = 0;
        ll s = 0;
        v->totals(l, s);
        logical += l;
        stored += s;
    }
    std::string best_id = best == nullptr ? "-" : best->vid;
    out.push_back("STATS volumes=" + std::to_string(vols.size()) + " snaps=" + std::to_string(total_snaps()) + " logical=" + std::to_string(logical) + " stored=" + std::to_string(stored) + " best=" + best_id);
    for (const Volume *v : vols) {
        ll l = 0;
        ll s = 0;
        v->totals(l, s);
        std::string mark = (best != nullptr && v->vid == best->vid) ? "*" : "-";
        out.push_back("  " + v->vid + " name=" + v->name + " comp=" + std::to_string(v->comp) + " snaps=" + std::to_string(v->snaps.size()) + " logical=" + std::to_string(l) + " saving=" + std::to_string(l - s) + " " + mark);
    }
}

} // namespace backup
