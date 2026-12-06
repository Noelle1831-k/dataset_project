#include "app.h"

static const char *STATUS_NAMES[] = {"active", "paused", "done"};

int store_count(const Store *store) {
    return store->count;
}

void store_init(Store *store) {
    store->count = 0;
    store->hist_count = 0;
}

int store_find(const Store *store, const char *sid) {
    int i;
    for (i = 0; i < store->count; i++) {
        if (strcmp(store->skills[i].sid, sid) == 0) {
            return i;
        }
    }
    return -1;
}

Skill *store_get(Store *store, const char *sid) {
    int idx = store_find(store, sid);
    if (idx < 0) {
        return NULL;
    }
    return &store->skills[idx];
}

int store_add(Store *store, const Skill *skill) {
    if (store->count >= MAX_SKILLS) {
        return 0;
    }
    store->skills[store->count] = *skill;
    store->count += 1;
    return 1;
}

int store_remove_at(Store *store, int idx) {
    int i;
    if (idx < 0 || idx >= store->count) {
        return 0;
    }
    for (i = idx; i + 1 < store->count; i++) {
        store->skills[i] = store->skills[i + 1];
    }
    store->count -= 1;
    return 1;
}

void skill_init(Skill *skill, const char *sid, const char *name, const char *category, int difficulty, int target) {
    strcpy(skill->sid, sid);
    strcpy(skill->name, name);
    strcpy(skill->category, category);
    skill->difficulty = difficulty;
    skill->target = target;
    skill->total_reps = 0;
    skill->total_points = 0;
    skill->best = 0;
    skill->log_count = 0;
    skill->status = 0;
}

void skill_clone(Skill *dst, const Skill *src) {
    *dst = *src;
}

int progress_of(const Skill *skill) {
    long long pct;
    if (skill->target <= 0) {
        return 0;
    }
    pct = (skill->total_points * 100) / skill->target;
    if (pct > 100) {
        return 100;
    }
    return (int)pct;
}

int status_index(const char *token) {
    int i;
    for (i = 0; i < 3; i++) {
        if (strcmp(token, STATUS_NAMES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

const char *skill_status_name(const Skill *skill) {
    if (skill->status >= 0 && skill->status < 3) {
        return STATUS_NAMES[skill->status];
    }
    return STATUS_NAMES[0];
}

int store_collect(Store *store, const char *category, Skill *pool[], int capacity) {
    int i;
    int n = 0;
    for (i = 0; i < store->count; i++) {
        if (n >= capacity) {
            break;
        }
        if (category != NULL && strcmp(store->skills[i].category, category) != 0) {
            continue;
        }
        pool[n] = &store->skills[i];
        n += 1;
    }
    return n;
}
