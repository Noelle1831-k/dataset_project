#include "common.h"

static const char *GOALS[] = {"strength", "cardio", "mobility"};
static const char *EQUIPS[] = {"none", "bands", "dumbbell", "bike"};
static const char *MUSCLES[] = {"legs", "core", "arms", "back", "cardio"};

static ErrCode int_field(const char *text, int low, int high, int *out) {
    int64_t value = 0;
    if (!lex_parse_int(text, &value)) {
        return ERR_TYPE;
    }
    if (!lex_in_range(value, low, high)) {
        return ERR_RANGE;
    }
    *out = (int)value;
    return ERR_NONE;
}

static bool goal_match(const char *goal, const char *muscle) {
    if (strcmp(goal, "strength") == 0) {
        return strcmp(muscle, "legs") == 0 || strcmp(muscle, "arms") == 0 ||
               strcmp(muscle, "back") == 0;
    }
    if (strcmp(goal, "cardio") == 0) {
        return strcmp(muscle, "cardio") == 0 || strcmp(muscle, "legs") == 0;
    }
    return strcmp(muscle, "core") == 0 || strcmp(muscle, "back") == 0;
}

ErrCode dom_build_exercise(char **args, Exercise *out) {
    memset(out, 0, sizeof(*out));
    if (!lex_parse_id(args[0], out->id, MAX_ID) ||
        !lex_parse_name(args[1], out->name, MAX_NAME) ||
        !lex_parse_enum(args[2], MUSCLES, 5, out->muscle, ENUM_BUF)) {
        return ERR_TYPE;
    }
    ErrCode rc = int_field(args[3], 1, 120, &out->minutes);
    if (rc != ERR_NONE) {
        return rc;
    }
    rc = int_field(args[4], 1, 5, &out->intensity);
    if (rc != ERR_NONE) {
        return rc;
    }
    if (!lex_parse_enum(args[5], EQUIPS, 4, out->equip, ENUM_BUF)) {
        return ERR_TYPE;
    }
    return ERR_NONE;
}

ErrCode dom_build_update(char **args, UpdatePatch *out) {
    memset(out, 0, sizeof(*out));
    if (!lex_parse_id(args[0], out->id, MAX_ID)) {
        return ERR_TYPE;
    }
    ErrCode rc = int_field(args[1], 1, 120, &out->minutes);
    if (rc != ERR_NONE) {
        return rc;
    }
    rc = int_field(args[2], 1, 5, &out->intensity);
    if (rc != ERR_NONE) {
        return rc;
    }
    if (!lex_parse_enum(args[3], EQUIPS, 4, out->equip, ENUM_BUF)) {
        return ERR_TYPE;
    }
    return ERR_NONE;
}

ErrCode dom_build_profile(char **args, Profile *out) {
    memset(out, 0, sizeof(*out));
    if (!lex_parse_id(args[0], out->uid, MAX_ID)) {
        return ERR_TYPE;
    }
    ErrCode rc = int_field(args[1], 1, 5, &out->level);
    if (rc != ERR_NONE) {
        return rc;
    }
    if (!lex_parse_enum(args[2], GOALS, 3, out->goal, ENUM_BUF)) {
        return ERR_TYPE;
    }
    rc = int_field(args[3], 10, 600, &out->minutes);
    if (rc != ERR_NONE) {
        return rc;
    }
    if (!lex_parse_enum(args[4], EQUIPS, 4, out->equip, ENUM_BUF)) {
        return ERR_TYPE;
    }
    return ERR_NONE;
}

ErrCode dom_build_log_args(char **args, LogArgs *out) {
    memset(out, 0, sizeof(*out));
    if (!lex_parse_id(args[0], out->uid, MAX_ID) ||
        !lex_parse_id(args[1], out->rid, MAX_ID)) {
        return ERR_TYPE;
    }
    ErrCode rc = int_field(args[2], 1, 300, &out->minutes);
    if (rc != ERR_NONE) {
        return rc;
    }
    return int_field(args[3], 1, 5, &out->effort);
}

int dom_target_intensity(const Profile *profile) {
    if (strcmp(profile->goal, "strength") == 0) {
        return profile->level;
    }
    if (strcmp(profile->goal, "cardio") == 0) {
        return profile->level + 1 > 5 ? 5 : profile->level + 1;
    }
    return 2;
}

typedef struct {
    Exercise ex;
    int match;
    int delta;
} Candidate;

static int candidate_cmp(const void *left, const void *right) {
    const Candidate *a = (const Candidate *)left;
    const Candidate *b = (const Candidate *)right;
    if (a->match != b->match) {
        return a->match - b->match;
    }
    if (a->delta != b->delta) {
        return a->delta - b->delta;
    }
    if (a->ex.minutes != b->ex.minutes) {
        return a->ex.minutes - b->ex.minutes;
    }
    return strcmp(a->ex.id, b->ex.id);
}

static int muscle_index(const char *muscle) {
    for (int i = 0; i < 5; i++) {
        if (strcmp(muscle, MUSCLES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

ErrCode dom_build_routine(const char *rid, const Profile *profile,
                          const Exercise *library, int count, Routine *out) {
    Candidate pool[MAX_EXERCISES];
    int pool_count = 0;
    int limit = profile->level + 1 > 5 ? 5 : profile->level + 1;
    int target = dom_target_intensity(profile);
    for (int i = 0; i < count; i++) {
        const Exercise *ex = &library[i];
        if (strcmp(ex->equip, "none") != 0 && strcmp(ex->equip, profile->equip) != 0) {
            continue;
        }
        if (ex->intensity > limit) {
            continue;
        }
        pool[pool_count].ex = *ex;
        pool[pool_count].match = goal_match(profile->goal, ex->muscle) ? 0 : 1;
        pool[pool_count].delta = abs(ex->intensity - target);
        pool_count++;
    }
    if (pool_count == 0) {
        return ERR_NOEXERCISE;
    }
    qsort(pool, (size_t)pool_count, sizeof(Candidate), candidate_cmp);
    memset(out, 0, sizeof(*out));
    strcpy(out->rid, rid);
    strcpy(out->uid, profile->uid);
    int64_t loads[5] = {0, 0, 0, 0, 0};
    int total = 0;
    for (int i = 0; i < pool_count; i++) {
        if (out->entry_count >= MAX_ENTRIES) {
            break;
        }
        if (total + pool[i].ex.minutes > profile->minutes) {
            continue;
        }
        strcpy(out->entries[out->entry_count], pool[i].ex.id);
        out->entry_count++;
        total += pool[i].ex.minutes;
        int slot = muscle_index(pool[i].ex.muscle);
        if (slot >= 0) {
            loads[slot] += (int64_t)pool[i].ex.minutes * pool[i].ex.intensity;
        }
    }
    if (out->entry_count == 0) {
        return ERR_RANGE;
    }
    int64_t best = -1;
    int64_t total_load = 0;
    for (int i = 0; i < 5; i++) {
        total_load += loads[i];
        if (loads[i] > best ||
            (loads[i] == best && (out->focus[0] == '\0' || strcmp(MUSCLES[i], out->focus) < 0))) {
            if (loads[i] > 0) {
                best = loads[i];
                strcpy(out->focus, MUSCLES[i]);
            }
        }
    }
    out->minutes = total;
    out->load = (int)total_load;
    return ERR_NONE;
}
