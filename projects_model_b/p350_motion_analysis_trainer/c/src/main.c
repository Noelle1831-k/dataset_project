#include "common.h"

static int dispatch_filter(Engine *eng, char args[][MAX_TOKEN], int argc) {
    if (argc != 2) {
        return EC_SYNTAX;
    }
    char sport[MAX_TOKEN];
    int64_t min_score = 0;
    int rc = srch_resolve_sport(args[0], sport, sizeof(sport));
    if (rc != EC_NONE) {
        return rc;
    }
    rc = lex_parse_int(args[1], 0, 10000, &min_score);
    if (rc != EC_NONE) {
        return rc;
    }
    Athlete *matches[MAX_ATHLETES];
    int count = srch_filter(&eng->reg, sport, min_score, matches, MAX_ATHLETES);
    printf("OK FILTER count=%d\n", count);
    for (int i = 0; i < count; i += 1) {
        Stats stats;
        char line[LINE_CAP];
        met_stats(matches[i], &stats);
        met_render_row(matches[i]->aid, &stats, line, sizeof(line));
        printf("%s\n", line);
    }
    return EC_NONE;
}

static int dispatch_leaderboard(Engine *eng, char args[][MAX_TOKEN], int argc) {
    if (argc != 1) {
        return EC_SYNTAX;
    }
    int64_t limit = 0;
    int rc = lex_parse_int(args[0], 1, 100, &limit);
    if (rc != EC_NONE) {
        return rc;
    }
    Athlete *ranked[MAX_ATHLETES];
    int count = srch_leader(&eng->reg, (int)limit, ranked, MAX_ATHLETES);
    printf("OK LEADERBOARD k=%d count=%d\n", (int)limit, count);
    for (int i = 0; i < count; i += 1) {
        char line[LINE_CAP];
        met_render_rank(i + 1, ranked[i]->aid, srch_score(ranked[i]), line, sizeof(line));
        printf("%s\n", line);
    }
    return EC_NONE;
}

static int dispatch_state(Engine *eng, int argc, bool *stop) {
    (void)stop;
    if (argc != 0) {
        return EC_SYNTAX;
    }
    printf("OK STATE athletes=%d samples=%" PRId64 " scored=%d seq=%d\n",
           eng->reg.count, eng->reg.sample_total,
           reg_scored_count(&eng->reg), eng->jrn.count);
    return EC_NONE;
}

static int dispatch(Engine *eng, const char *command, char args[][MAX_TOKEN], int argc, bool *stop) {
    *stop = false;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        *stop = true;
        return EC_NONE;
    }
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
        rc = ops_register(eng, aid, sport, true);
        if (rc != EC_NONE) {
            return rc;
        }
        printf("OK REGISTER id=%s sport=%s\n", aid, sport);
        return EC_NONE;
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
        rc = ops_capture(eng, aid, tick, joint, angle, true, &accuracy);
        if (rc != EC_NONE) {
            return rc;
        }
        printf("OK CAPTURE id=%s tick=%" PRId64 " joint=%s angle=%" PRId64 " accuracy=%" PRId64 "\n",
               aid, tick, joint, angle, accuracy);
        return EC_NONE;
    }
    if (strcmp(command, "EVAL") == 0 || strcmp(command, "REPORT") == 0) {
        if (argc != 1) {
            return EC_SYNTAX;
        }
        char aid[MAX_TOKEN];
        int rc = lex_parse_name(args[0], 16, aid, sizeof(aid));
        if (rc != EC_NONE) {
            return rc;
        }
        Athlete *athlete = reg_find(&eng->reg, aid);
        if (athlete == NULL) {
            return EC_NO_ATHLETE;
        }
        Stats stats;
        char line[LINE_CAP];
        met_stats(athlete, &stats);
        if (strcmp(command, "EVAL") == 0) {
            met_render_eval(aid, &stats, line, sizeof(line));
        } else {
            met_render_report(aid, &stats, line, sizeof(line));
        }
        printf("%s\n", line);
        return EC_NONE;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        if (argc != 1) {
            return EC_SYNTAX;
        }
        int64_t depth = 0;
        int rc = lex_parse_int(args[0], 1, TICK_MAX_VALUE, &depth);
        if (rc != EC_NONE) {
            return rc;
        }
        int remaining = 0;
        rc = ops_rollback(eng, (int)depth, &remaining);
        if (rc != EC_NONE) {
            return rc;
        }
        printf("OK ROLLBACK undone=%" PRId64 " seq=%d\n", depth, remaining);
        return EC_NONE;
    }
    if (strcmp(command, "FILTER") == 0) {
        return dispatch_filter(eng, args, argc);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return dispatch_leaderboard(eng, args, argc);
    }
    if (strcmp(command, "STATE") == 0) {
        return dispatch_state(eng, argc, stop);
    }
    return EC_UNKNOWN_CMD;
}

int main(void) {
    static Engine eng;
    char buffer[512];
    ops_init(&eng);
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        size_t length = strlen(buffer);
        while (length > 0 && (buffer[length - 1] == '\n' || buffer[length - 1] == '\r')) {
            buffer[length - 1] = '\0';
            length -= 1;
        }
        char command[MAX_TOKEN];
        char args[MAX_LINE_TOKENS][MAX_TOKEN];
        int argc = 0;
        int rc = lex_parse_line(buffer, command, args, &argc);
        if (rc != EC_NONE) {
            printf("ERR %s\n", lex_err_text(rc));
            continue;
        }
        if (command[0] == '\0') {
            continue;
        }
        bool stop = false;
        rc = dispatch(&eng, command, args, argc, &stop);
        if (rc != EC_NONE) {
            printf("ERR %s\n", lex_err_text(rc));
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
