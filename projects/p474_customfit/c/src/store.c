#include "app.h"

void store_init(Store *store) {
    memset(store, 0, sizeof(*store));
}

Profile *store_find_profile(Store *store, const char *uid) {
    int index = 0;
    while (index < store->profile_count) {
        if (strcmp(store->profiles[index].uid, uid) == 0) {
            return &store->profiles[index];
        }
        index += 1;
    }
    return NULL;
}

Exercise *store_find_exercise(Store *store, const char *eid) {
    int index = 0;
    while (index < store->exercise_count) {
        if (strcmp(store->exercises[index].eid, eid) == 0) {
            return &store->exercises[index];
        }
        index += 1;
    }
    return NULL;
}

Profile *store_require_profile(Store *store, const char *uid, const char **error) {
    Profile *profile = store_find_profile(store, uid);
    if (profile == NULL) {
        *error = "USER_NOT_FOUND";
        return NULL;
    }
    return profile;
}

Exercise *store_require_exercise(Store *store, const char *eid, const char **error) {
    Exercise *exercise = store_find_exercise(store, eid);
    if (exercise == NULL) {
        *error = "EXERCISE_NOT_FOUND";
        return NULL;
    }
    return exercise;
}

void store_put_profile(Store *store, const Profile *profile) {
    Profile *existing = store_find_profile(store, profile->uid);
    if (existing != NULL) {
        *existing = *profile;
        return;
    }
    if (store->profile_count < MAX_PROFILES) {
        store->profiles[store->profile_count] = *profile;
        store->profile_count += 1;
    }
}

int store_remove_profile(Store *store, const char *uid) {
    int index = 0;
    while (index < store->profile_count) {
        if (strcmp(store->profiles[index].uid, uid) == 0) {
            int move = index;
            while (move + 1 < store->profile_count) {
                store->profiles[move] = store->profiles[move + 1];
                move += 1;
            }
            store->profile_count -= 1;
            return 1;
        }
        index += 1;
    }
    return 0;
}

void store_put_exercise(Store *store, const Exercise *exercise) {
    Exercise *existing = store_find_exercise(store, exercise->eid);
    if (existing != NULL) {
        *existing = *exercise;
        return;
    }
    if (store->exercise_count < MAX_EXERCISES) {
        store->exercises[store->exercise_count] = *exercise;
        store->exercise_count += 1;
    }
}

int store_remove_exercise(Store *store, const char *eid) {
    int index = 0;
    while (index < store->exercise_count) {
        if (strcmp(store->exercises[index].eid, eid) == 0) {
            int move = index;
            while (move + 1 < store->exercise_count) {
                store->exercises[move] = store->exercises[move + 1];
                move += 1;
            }
            store->exercise_count -= 1;
            return 1;
        }
        index += 1;
    }
    return 0;
}

int store_append_log(Store *store, const Log *log) {
    if (store->log_count >= MAX_LOGS) {
        return 0;
    }
    store->logs[store->log_count] = *log;
    store->log_count += 1;
    return 1;
}

int store_remove_matching_log(Store *store, const Log *wanted) {
    int index = store->log_count - 1;
    while (index >= 0) {
        Log *entry = &store->logs[index];
        if (strcmp(entry->uid, wanted->uid) == 0 && strcmp(entry->eid, wanted->eid) == 0 &&
            entry->day == wanted->day && entry->minutes == wanted->minutes) {
            int move = index;
            while (move + 1 < store->log_count) {
                store->logs[move] = store->logs[move + 1];
                move += 1;
            }
            store->log_count -= 1;
            return 1;
        }
        index -= 1;
    }
    return 0;
}
