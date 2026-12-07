#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

void reg_snapshot(const Registry *source, Registry *target) {
    memcpy(target, source, sizeof(*source));
}

void reg_restore(Registry *target, const Registry *source) {
    memcpy(target, source, sizeof(*source));
}

Exercise *reg_find_exercise(Registry *registry, const char *id) {
    for (int i = 0; i < registry->exercise_count; i++) {
        if (strcmp(registry->exercises[i].id, id) == 0) {
            return &registry->exercises[i];
        }
    }
    return NULL;
}

Profile *reg_find_profile(Registry *registry, const char *uid) {
    for (int i = 0; i < registry->profile_count; i++) {
        if (strcmp(registry->profiles[i].uid, uid) == 0) {
            return &registry->profiles[i];
        }
    }
    return NULL;
}

Routine *reg_find_routine(Registry *registry, const char *rid) {
    for (int i = 0; i < registry->routine_count; i++) {
        if (strcmp(registry->routines[i].rid, rid) == 0) {
            return &registry->routines[i];
        }
    }
    return NULL;
}

ErrCode reg_add_exercise(Registry *registry, const Exercise *exercise, int *total) {
    if (registry->exercise_count >= MAX_EXERCISES) {
        return ERR_RANGE;
    }
    registry->exercises[registry->exercise_count] = *exercise;
    registry->exercise_count++;
    *total = registry->exercise_count;
    return ERR_NONE;
}

ErrCode reg_update_exercise(Registry *registry, const UpdatePatch *patch,
                            Exercise *saved) {
    Exercise *current = reg_find_exercise(registry, patch->id);
    if (current == NULL) {
        return ERR_NOTFOUND;
    }
    current->minutes = patch->minutes;
    current->intensity = patch->intensity;
    strcpy(current->equip, patch->equip);
    *saved = *current;
    return ERR_NONE;
}

void reg_put_profile(Registry *registry, const Profile *profile) {
    Profile *existing = reg_find_profile(registry, profile->uid);
    if (existing != NULL) {
        *existing = *profile;
        return;
    }
    if (registry->profile_count < MAX_PROFILES) {
        registry->profiles[registry->profile_count] = *profile;
        registry->profile_count++;
    }
}

ErrCode reg_add_routine(Registry *registry, const Routine *routine) {
    if (registry->routine_count >= MAX_ROUTINES) {
        return ERR_RANGE;
    }
    registry->routines[registry->routine_count] = *routine;
    registry->routine_count++;
    return ERR_NONE;
}

void reg_add_log(Registry *registry, const LogEntry *entry) {
    if (registry->log_count < MAX_LOGS) {
        registry->logs[registry->log_count] = *entry;
        registry->log_count++;
    }
}
