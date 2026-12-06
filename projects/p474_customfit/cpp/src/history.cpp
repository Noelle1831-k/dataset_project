#include "app.hpp"

using namespace std;

namespace history {

void record_profile(Store &store, const string &uid, bool existed, const Profile *old_profile) {
    HistoryEntry entry;
    entry.kind = "PROFILE";
    entry.uid = uid;
    entry.existed = existed;
    if (old_profile != nullptr) {
        entry.old_profile = *old_profile;
    }
    store.history.push_back(entry);
}

void record_add(Store &store, const string &eid) {
    HistoryEntry entry;
    entry.kind = "ADD";
    entry.eid = eid;
    store.history.push_back(entry);
}

void record_log(Store &store, const Log &log) {
    HistoryEntry entry;
    entry.kind = "LOG";
    entry.log = log;
    store.history.push_back(entry);
}

bool undo_last(Store &store, string &kind, string &error) {
    if (store.history.empty()) {
        error = "NO_HISTORY";
        return false;
    }
    HistoryEntry entry = store.history.back();
    store.history.pop_back();
    kind = entry.kind;
    if (entry.kind == "PROFILE") {
        if (entry.existed) {
            store.profiles[entry.uid] = entry.old_profile;
        } else {
            store.profiles.erase(entry.uid);
        }
        return true;
    }
    if (entry.kind == "ADD") {
        store.exercises.erase(entry.eid);
        return true;
    }
    if (entry.kind == "LOG") {
        storelib::remove_matching_log(store, entry.log);
        return true;
    }
    error = "NO_HISTORY";
    return false;
}

}
