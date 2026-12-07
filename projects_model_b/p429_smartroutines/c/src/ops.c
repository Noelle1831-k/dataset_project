#include "common.h"

static const char *MUSCLES[] = {"legs", "core", "arms", "back", "cardio"};

static ErrCode parse_bound(const char *text, int low, int high, int *out) {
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

ErrCode ops_add(Registry *registry, Journal *journal, char **args) {
    Exercise exercise;
    ErrCode rc = dom_build_exercise(args, &exercise);
    if (rc != ERR_NONE) {
        return rc;
    }
    if (reg_find_exercise(registry, exercise.id) != NULL) {
        return ERR_DUP;
    }
    jrn_record(journal);
    int total = 0;
    rc = reg_add_exercise(registry, &exercise, &total);
    if (rc != ERR_NONE) {
        return rc;
    }
    printf("OK ADD id=%s total=%d\n", exercise.id, total);
    return ERR_NONE;
}

ErrCode ops_update(Registry *registry, Journal *journal, char **args) {
    UpdatePatch patch;
    ErrCode rc = dom_build_update(args, &patch);
    if (rc != ERR_NONE) {
        return rc;
    }
    if (reg_find_exercise(registry, patch.id) == NULL) {
        return ERR_NOTFOUND;
    }
    jrn_record(journal);
    Exercise saved;
    rc = reg_update_exercise(registry, &patch, &saved);
    if (rc != ERR_NONE) {
        return rc;
    }
    printf("OK UPDATE id=%s minutes=%d intensity=%d\n", saved.id, saved.minutes,
           saved.intensity);
    return ERR_NONE;
}

ErrCode ops_profile(Registry *registry, Journal *journal, char **args) {
    Profile profile;
    ErrCode rc = dom_build_profile(args, &profile);
    if (rc != ERR_NONE) {
        return rc;
    }
    jrn_record(journal);
    reg_put_profile(registry, &profile);
    printf("OK PROFILE uid=%s level=%d goal=%s budget=%d\n", profile.uid,
           profile.level, profile.goal, profile.minutes);
    return ERR_NONE;
}

ErrCode ops_gen(Registry *registry, Journal *journal, char **args) {
    char uid[MAX_ID];
    char rid[MAX_ID];
    if (!lex_parse_id(args[0], uid, sizeof(uid)) ||
        !lex_parse_id(args[1], rid, sizeof(rid))) {
        return ERR_TYPE;
    }
    Profile *profile = reg_find_profile(registry, uid);
    if (profile == NULL) {
        return ERR_NOPROFILE;
    }
    if (reg_find_routine(registry, rid) != NULL) {
        return ERR_DUP;
    }
    Routine routine;
    ErrCode rc = dom_build_routine(rid, profile, registry->exercises,
                                   registry->exercise_count, &routine);
    if (rc != ERR_NONE) {
        return rc;
    }
    jrn_record(journal);
    rc = reg_add_routine(registry, &routine);
    if (rc != ERR_NONE) {
        return rc;
    }
    printf("OK GEN rid=%s uid=%s entries=%d minutes=%d load=%d focus=%s\n",
           routine.rid, routine.uid, routine.entry_count, routine.minutes,
           routine.load, routine.focus);
    return ERR_NONE;
}

ErrCode ops_filter(Registry *registry, char **args) {
    char muscle[ENUM_BUF];
    if (!lex_parse_enum(args[0], MUSCLES, 5, muscle, sizeof(muscle))) {
        return ERR_TYPE;
    }
    int maxmin = 0;
    ErrCode rc = parse_bound(args[1], 1, 120, &maxmin);
    if (rc != ERR_NONE) {
        return rc;
    }
    Exercise rows[MAX_EXERCISES];
    int count = srch_filter(registry, muscle, maxmin, rows, MAX_EXERCISES);
    met_render_filter(rows, count);
    return ERR_NONE;
}

ErrCode ops_log(Registry *registry, Journal *journal, char **args) {
    LogArgs log;
    ErrCode rc = dom_build_log_args(args, &log);
    if (rc != ERR_NONE) {
        return rc;
    }
    if (reg_find_profile(registry, log.uid) == NULL) {
        return ERR_NOPROFILE;
    }
    Routine *routine = reg_find_routine(registry, log.rid);
    if (routine == NULL) {
        return ERR_NOTFOUND;
    }
    if (strcmp(routine->uid, log.uid) != 0) {
        return ERR_MISMATCH;
    }
    int score = (int)met_score(log.minutes, log.effort, routine->minutes);
    jrn_record(journal);
    LogEntry entry;
    memset(&entry, 0, sizeof(entry));
    strcpy(entry.uid, log.uid);
    strcpy(entry.rid, log.rid);
    entry.minutes = log.minutes;
    entry.effort = log.effort;
    entry.score = score;
    reg_add_log(registry, &entry);
    printf("OK LOG uid=%s rid=%s score=%d total=%d\n", log.uid, log.rid, score,
           registry->log_count);
    return ERR_NONE;
}

ErrCode ops_report(Registry *registry, char **args) {
    char uid[MAX_ID];
    if (!lex_parse_id(args[0], uid, sizeof(uid))) {
        return ERR_TYPE;
    }
    char line[512];
    ErrCode rc = met_report(registry, uid, line, sizeof(line));
    if (rc != ERR_NONE) {
        return rc;
    }
    printf("%s\n", line);
    return ERR_NONE;
}

ErrCode ops_leaderboard(Registry *registry, char **args) {
    int k = 0;
    ErrCode rc = parse_bound(args[0], 1, 10, &k);
    if (rc != ERR_NONE) {
        return rc;
    }
    LeaderRow rows[MAX_PROFILES];
    int count = srch_leaderboard(registry, k, rows, MAX_PROFILES);
    met_render_leaderboard(rows, count);
    return ERR_NONE;
}

ErrCode ops_rollback(Registry *registry, Journal *journal, char **args) {
    (void)registry;
    int steps = 0;
    ErrCode rc = parse_bound(args[0], 1, 50, &steps);
    if (rc != ERR_NONE) {
        return rc;
    }
    if (!jrn_can_undo(journal, steps)) {
        return ERR_RANGE;
    }
    int remaining = jrn_undo(journal, steps);
    printf("OK ROLLBACK restored=%d depth=%d\n", steps, remaining);
    return ERR_NONE;
}
