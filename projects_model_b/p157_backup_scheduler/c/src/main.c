#include "common.h"

static const char *REGISTER_KEYS[] = {"id", "src", "dest", "freq", "size", "priority"};
static const char *FILTER_KEYS[] = {"freq", "dest", "status", "min_size", "max_size"};
static const char *ID_KEYS[] = {"id"};
static const char *UPDATE_KEYS[] = {"id", "field", "value"};
static const char *RUN_KEYS[] = {"id", "result", "bytes"};
static const char *STEP_KEYS[] = {"steps"};
static const char *TOP_KEYS[] = {"top"};

static void report_error(void) {
    printf("ERR %s\n", err_get());
}

static void upper_copy(const char *source, char *target, size_t cap) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < cap) {
        char ch = source[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        target[index] = ch;
        index++;
    }
    target[index] = '\0';
}

static StatusCode decode_bounds(const PairSet *pairs, Bounds *bounds) {
    memset(bounds, 0, sizeof(Bounds));
    const char *value = lex_value(pairs, "freq");
    if (value != NULL) {
        if (dom_check_freq(value) != ST_OK) {
            return ST_BAD_ARG;
        }
        bounds->has_freq = true;
        snprintf(bounds->freq, sizeof(bounds->freq), "%s", value);
    }
    value = lex_value(pairs, "dest");
    if (value != NULL) {
        bounds->has_dest = true;
        snprintf(bounds->dest, sizeof(bounds->dest), "%s", value);
    }
    value = lex_value(pairs, "status");
    if (value != NULL) {
        if (!dom_valid_status(value)) {
            err_set("BAD_STATUS");
            return ST_BAD_ARG;
        }
        bounds->has_status = true;
        snprintf(bounds->status, sizeof(bounds->status), "%s", value);
    }
    value = lex_value(pairs, "min_size");
    if (value != NULL) {
        if (lex_int(value, 0, 1000000, "BAD_SIZE", &bounds->min_size) != ST_OK) {
            return ST_BAD_ARG;
        }
        bounds->has_min = true;
    }
    value = lex_value(pairs, "max_size");
    if (value != NULL) {
        if (lex_int(value, 0, 1000000, "BAD_SIZE", &bounds->max_size) != ST_OK) {
            return ST_BAD_ARG;
        }
        bounds->has_max = true;
    }
    if (bounds->has_min && bounds->has_max && bounds->min_size > bounds->max_size) {
        err_set("BAD_SIZE");
        return ST_BAD_ARG;
    }
    return ST_OK;
}

static int run_filter(OpEngine *eng, const PairSet *pairs) {
    if (lex_reject(pairs, FILTER_KEYS, 5) != ST_OK) {
        return -1;
    }
    Bounds bounds;
    if (decode_bounds(pairs, &bounds) != ST_OK) {
        return -1;
    }
    Job rows[MAX_JOBS];
    int count = srch_filter(eng->reg, &bounds, rows, MAX_JOBS);
    char line[256];
    printf("FILTER count=%d\n", count);
    for (int index = 0; index < count; index++) {
        met_render_job(&rows[index], line, sizeof(line));
        printf("%s\n", line);
    }
    return 0;
}

static int run_leaderboard(OpEngine *eng, const PairSet *pairs) {
    int64_t top = 0;
    if (lex_int(lex_value(pairs, "top"), 1, 50, "BAD_TOP", &top) != ST_OK) {
        return -1;
    }
    Job rows[MAX_JOBS];
    int count = srch_leaderboard(eng->reg, top, rows, MAX_JOBS);
    char line[256];
    printf("LEADERBOARD top=%" PRId64 "\n", top);
    for (int index = 0; index < count; index++) {
        met_render_rank(index + 1, &rows[index], line, sizeof(line));
        printf("%s\n", line);
    }
    return 0;
}

static int run_report(OpEngine *eng, const PairSet *pairs) {
    if (lex_reject(pairs, NULL, 0) != ST_OK) {
        return -1;
    }
    Stats stats;
    met_summarize(eng->reg->jobs, eng->reg->count, &stats);
    char line[256];
    met_render_report_jobs(&stats, line, sizeof(line));
    printf("%s\n", line);
    met_render_report_status(eng->reg, line, sizeof(line));
    printf("%s\n", line);
    met_render_report_bytes(&stats, line, sizeof(line));
    printf("%s\n", line);
    met_render_report_sizes(&stats, line, sizeof(line));
    printf("%s\n", line);
    met_render_report_journal(eng->jrn, line, sizeof(line));
    printf("%s\n", line);
    return 0;
}

static int run_inspect(OpEngine *eng, const PairSet *pairs, char *out, size_t cap) {
    Job *job = reg_find(eng->reg, lex_value(pairs, "id"));
    if (job == NULL) {
        err_set("NOT_FOUND");
        return -1;
    }
    met_render_inspect(job, out, cap);
    return 0;
}

static int dispatch(char *verb, OpEngine *eng, const PairSet *pairs) {
    char out[256];
    if (strcmp(verb, "REGISTER") == 0) {
        if (lex_require(pairs, REGISTER_KEYS, 6) != ST_OK ||
            lex_reject(pairs, REGISTER_KEYS, 6) != ST_OK) {
            return -1;
        }
        if (ops_register(eng, pairs, out, sizeof(out)) != ST_OK) {
            return -1;
        }
        printf("%s\n", out);
        return 0;
    }
    if (strcmp(verb, "UPDATE") == 0) {
        if (lex_require(pairs, UPDATE_KEYS, 3) != ST_OK ||
            lex_reject(pairs, UPDATE_KEYS, 3) != ST_OK) {
            return -1;
        }
        if (ops_update(eng, pairs, out, sizeof(out)) != ST_OK) {
            return -1;
        }
        printf("%s\n", out);
        return 0;
    }
    if (strcmp(verb, "REMOVE") == 0) {
        if (lex_require(pairs, ID_KEYS, 1) != ST_OK ||
            lex_reject(pairs, ID_KEYS, 1) != ST_OK) {
            return -1;
        }
        if (ops_remove(eng, pairs, out, sizeof(out)) != ST_OK) {
            return -1;
        }
        printf("%s\n", out);
        return 0;
    }
    if (strcmp(verb, "RUN") == 0) {
        if (lex_require(pairs, RUN_KEYS, 3) != ST_OK ||
            lex_reject(pairs, RUN_KEYS, 3) != ST_OK) {
            return -1;
        }
        if (ops_run(eng, pairs, out, sizeof(out)) != ST_OK) {
            return -1;
        }
        printf("%s\n", out);
        return 0;
    }
    if (strcmp(verb, "ROLLBACK") == 0) {
        if (lex_require(pairs, STEP_KEYS, 1) != ST_OK ||
            lex_reject(pairs, STEP_KEYS, 1) != ST_OK) {
            return -1;
        }
        if (ops_rollback(eng, pairs, out, sizeof(out)) != ST_OK) {
            return -1;
        }
        printf("%s\n", out);
        return 0;
    }
    if (strcmp(verb, "FILTER") == 0) {
        return run_filter(eng, pairs);
    }
    if (strcmp(verb, "LEADERBOARD") == 0) {
        if (lex_require(pairs, TOP_KEYS, 1) != ST_OK ||
            lex_reject(pairs, TOP_KEYS, 1) != ST_OK) {
            return -1;
        }
        return run_leaderboard(eng, pairs);
    }
    if (strcmp(verb, "REPORT") == 0) {
        return run_report(eng, pairs);
    }
    if (strcmp(verb, "INSPECT") == 0) {
        if (lex_require(pairs, ID_KEYS, 1) != ST_OK ||
            lex_reject(pairs, ID_KEYS, 1) != ST_OK) {
            return -1;
        }
        if (run_inspect(eng, pairs, out, sizeof(out)) != ST_OK) {
            return -1;
        }
        printf("%s\n", out);
        return 0;
    }
    err_set("UNKNOWN_CMD");
    return -1;
}

int main(void) {
    char line[LINE_MAX_LEN];
    Registry reg;
    JournalLog jrn;
    OpEngine eng;
    reg_init(&reg);
    jrn_init(&jrn);
    eng.reg = &reg;
    eng.jrn = &jrn;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int ntok = lex_tokenize(line, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        char verb[TOKEN_MAX];
        upper_copy(tokens[0], verb, sizeof(verb));
        PairSet pairs;
        if (lex_pairs(tokens + 1, ntok - 1, &pairs) != ST_OK) {
            report_error();
            continue;
        }
        if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
            if (lex_reject(&pairs, NULL, 0) != ST_OK) {
                report_error();
                continue;
            }
            break;
        }
        if (dispatch(verb, &eng, &pairs) != 0) {
            report_error();
        }
    }
    jrn_free(&jrn);
    return 0;
}
