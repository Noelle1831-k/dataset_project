#include "app.h"

void mutations_save_profile(Store *store, const Profile *spec) {
    Profile *old = store_find_profile(store, spec->uid);
    int existed = old != NULL;
    Profile snapshot;
    memset(&snapshot, 0, sizeof(snapshot));
    if (old != NULL) {
        snapshot = *old;
    }
    history_record_profile(store, spec, existed, existed ? &snapshot : NULL);
    store_put_profile(store, spec);
}

int mutations_add_exercise(Store *store, const Exercise *spec, const char **error) {
    if (store_find_exercise(store, spec->eid) != NULL) {
        *error = "DUP_EXERCISE";
        return 0;
    }
    history_record_add(store, spec->eid);
    store_put_exercise(store, spec);
    return 1;
}

int mutations_log_session(Store *store, const Log *spec, Log *saved, const char **error) {
    Profile *profile = store_require_profile(store, spec->uid, error);
    if (profile == NULL) {
        return 0;
    }
    Exercise *exercise = store_require_exercise(store, spec->eid, error);
    if (exercise == NULL) {
        return 0;
    }
    memset(saved, 0, sizeof(*saved));
    strcpy(saved->uid, profile->uid);
    strcpy(saved->eid, exercise->eid);
    saved->day = spec->day;
    saved->minutes = spec->minutes;
    history_record_log(store, saved);
    if (!store_append_log(store, saved)) {
        *error = "NO_HISTORY";
        return 0;
    }
    return 1;
}
