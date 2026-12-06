#include "app.hpp"

using namespace std;

namespace mutations {

bool save_profile(Store &store, const Profile &spec, string &error) {
    error = "";
    Profile *old = storelib::find_profile(store, spec.uid);
    bool existed = old != nullptr;
    Profile snapshot;
    if (old != nullptr) {
        snapshot = *old;
    }
    history::record_profile(store, spec.uid, existed, existed ? &snapshot : nullptr);
    Profile saved = spec;
    storelib::put_profile(store, saved);
    return true;
}

bool add_exercise(Store &store, const Exercise &spec, string &error) {
    error = "";
    Exercise *existing = storelib::find_exercise(store, spec.eid);
    if (existing != nullptr) {
        error = "DUP_EXERCISE";
        return false;
    }
    history::record_add(store, spec.eid);
    storelib::put_exercise(store, spec);
    return true;
}

bool log_session(Store &store, const Log &spec, Log &saved, string &error) {
    error = "";
    Profile *profile = nullptr;
    if (!storelib::require_profile(store, spec.uid, profile, error)) {
        return false;
    }
    Exercise *exercise = nullptr;
    if (!storelib::require_exercise(store, spec.eid, exercise, error)) {
        return false;
    }
    saved.uid = profile->uid;
    saved.eid = exercise->eid;
    saved.day = spec.day;
    saved.minutes = spec.minutes;
    history::record_log(store, saved);
    storelib::append_log(store, saved);
    return true;
}

}
