#include "common.h"

void ops_init(Engine *eng) {
    reg_init(&eng->reg);
    jrn_init(&eng->jrn);
}

int ops_register(Engine *eng, const char *aid, const char *sport, bool record) {
    Athlete athlete;
    int rc = dom_build_athlete(&athlete, aid, sport);
    if (rc != EC_NONE) {
        return rc;
    }
    rc = reg_add(&eng->reg, &athlete);
    if (rc != EC_NONE) {
        return rc;
    }
    if (record) {
        char args[2][MAX_TOKEN];
        snprintf(args[0], MAX_TOKEN, "%s", aid);
        snprintf(args[1], MAX_TOKEN, "%s", sport);
        return jrn_record(&eng->jrn, "REGISTER", args, 2);
    }
    return EC_NONE;
}

int ops_capture(Engine *eng, const char *aid, int64_t tick, const char *joint, int64_t angle, bool record, int64_t *accuracy) {
    Athlete *athlete = reg_find(&eng->reg, aid);
    if (athlete == NULL) {
        return EC_NO_ATHLETE;
    }
    int rc = reg_store_sample(&eng->reg, athlete, tick, joint, angle, accuracy);
    if (rc != EC_NONE) {
        return rc;
    }
    if (record) {
        char args[4][MAX_TOKEN];
        snprintf(args[0], MAX_TOKEN, "%s", aid);
        snprintf(args[1], MAX_TOKEN, "%" PRId64, tick);
        snprintf(args[2], MAX_TOKEN, "%s", joint);
        snprintf(args[3], MAX_TOKEN, "%" PRId64, angle);
        rc = jrn_record(&eng->jrn, "CAPTURE", args, 4);
        if (rc != EC_NONE) {
            return rc;
        }
    }
    return EC_NONE;
}

int ops_rollback(Engine *eng, int count, int *remaining) {
    int rc = jrn_truncate(&eng->jrn, count);
    if (rc != EC_NONE) {
        return rc;
    }
    *remaining = eng->jrn.count;
    return ops_rebuild(eng);
}

int ops_rebuild(Engine *eng) {
    reg_init(&eng->reg);
    for (int i = 0; i < eng->jrn.count; i += 1) {
        char command[MAX_TOKEN];
        char args[MAX_LINE_TOKENS][MAX_TOKEN];
        int argc = 0;
        int rc = lex_parse_line(eng->jrn.entries[i], command, args, &argc);
        if (rc != EC_NONE) {
            return rc;
        }
        rc = ops_replay(eng, command, args, argc);
        if (rc != EC_NONE) {
            return rc;
        }
    }
    return EC_NONE;
}

int ops_replay(Engine *eng, const char *command, char args[][MAX_TOKEN], int argc) {
    if (strcmp(command, "REGISTER") == 0) {
        if (argc != 2) {
            return EC_SYNTAX;
        }
        char aid[MAX_TOKEN];
        char sport[MAX_TOKEN];
        int rc = lex_parse_name(args[0], 16, aid, sizeof(aid));
        if (rc != EC_NONE) {
            return rc;
        }
        rc = lex_parse_word(args[1], sport, sizeof(sport));
        if (rc != EC_NONE) {
            return rc;
        }
        return ops_register(eng, aid, sport, false);
    }
    if (strcmp(command, "CAPTURE") == 0) {
        if (argc != 4) {
            return EC_SYNTAX;
        }
        char aid[MAX_TOKEN];
        char joint[MAX_TOKEN];
        int64_t tick = 0;
        int64_t angle = 0;
        int64_t accuracy = 0;
        int rc = lex_parse_name(args[0], 16, aid, sizeof(aid));
        if (rc != EC_NONE) {
            return rc;
        }
        rc = lex_parse_int(args[1], TICK_MIN_VALUE, TICK_MAX_VALUE, &tick);
        if (rc != EC_NONE) {
            return rc;
        }
        rc = lex_parse_word(args[2], joint, sizeof(joint));
        if (rc != EC_NONE) {
            return rc;
        }
        rc = lex_parse_int(args[3], ANGLE_MIN_VALUE, ANGLE_MAX_VALUE, &angle);
        if (rc != EC_NONE) {
            return rc;
        }
        return ops_capture(eng, aid, tick, joint, angle, false, &accuracy);
    }
    return EC_UNKNOWN_CMD;
}
