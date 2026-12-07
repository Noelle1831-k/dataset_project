#include "common.hpp"
using namespace std;
using namespace engine;

static vector<string> success(const string &message, const Entry &entry) {
    vector<string> lines;
    lines.push_back(message);
    if (dom_alert(entry)) {
        lines.push_back("ALERT path=" + entry.path + " threshold=1000000");
    }
    return lines;
}

vector<string> engine::ops_add(Registry &registry, Journal &journal,
                               const string &path, i64 size, const string &kind) {
    if (reg_get(registry, path) != nullptr) {
        return {"ERR EXISTS"};
    }
    Entry entry;
    if (!dom_build(path, size, kind, entry)) {
        return {"ERR ARG"};
    }
    Entry prior;
    prior.path = path;
    jrn_record(journal, prior, false);
    if (!reg_put(registry, entry)) {
        return {"ERR BOUNDS"};
    }
    return success("OK ADD path=" + path + " size=" + to_string(size), entry);
}

vector<string> engine::ops_update(Registry &registry, Journal &journal,
                                  const string &path, i64 size) {
    const Entry *old = reg_get(registry, path);
    if (old == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    Entry entry;
    if (!dom_build(path, size, old->kind, entry)) {
        return {"ERR ARG"};
    }
    jrn_record(journal, *old, true);
    reg_put(registry, entry);
    return success("OK UPDATE path=" + path + " size=" + to_string(size), entry);
}

string engine::ops_remove(Registry &registry, Journal &journal, const string &path) {
    const Entry *old = reg_get(registry, path);
    if (old == nullptr) {
        return "ERR NOT_FOUND";
    }
    jrn_record(journal, *old, true);
    reg_remove(registry, path);
    return "OK REMOVE path=" + path;
}

string engine::ops_rollback(Registry &registry, Journal &journal, i64 steps) {
    if (jrn_depth(journal) == 0) {
        return "ERR EMPTY";
    }
    const int restored = jrn_replay(registry, journal, steps);
    return "OK ROLLBACK steps=" + to_string(steps) + " restored=" + to_string(restored);
}
