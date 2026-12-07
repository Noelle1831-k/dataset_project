#include "common.h"

static const char *const SORT_KEYS[] = {"id", "days", "budget", "score"};
static const char *const ORDERS[] = {"asc", "desc"};
static const char *const REG_KEYS[] = {"id", "dest", "days", "budget", "mode"};
static const char *const UPD_KEYS[] = {"id", "days", "budget"};
static const char *const ID_KEYS[] = {"id"};
static const char *const N_KEYS[] = {"n"};
static const char *const FILTER_KEYS[] = {"mode", "min_days", "max_days", "min_score",
                                          "sort", "order", "limit"};
static const char *const TOP_KEYS[] = {"top"};

static Registry g_reg;
static Journal g_jrn;
static Trip g_rows[REG_MAX];

static StatusCode need_word(const Pairs *pairs, const char *key, size_t low, size_t high,
                            char *out, size_t cap) {
    const char *text = lex_find(pairs, key);
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    return lex_word(text, low, high, out, cap);
}

static StatusCode need_int(const Pairs *pairs, const char *key, int64_t low, int64_t high,
                           int64_t *out) {
    const char *text = lex_find(pairs, key);
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    return lex_int(text, low, high, out);
}

static StatusCode do_register(const Pairs *pairs) {
    char id[16];
    char dest[24];
    int64_t days = 0;
    int64_t budget = 0;
    const char *mode_text = NULL;
    Trip trip;
    StatusCode status = need_word(pairs, "id", ID_MIN, ID_MAX, id, sizeof(id));
    if (status == ST_OK) {
        status = need_word(pairs, "dest", DEST_MIN, DEST_MAX, dest, sizeof(dest));
    }
    if (status == ST_OK) {
        status = need_int(pairs, "days", DAYS_MIN, DAYS_MAX, &days);
    }
    if (status == ST_OK) {
        status = need_int(pairs, "budget", BUDGET_MIN, BUDGET_MAX, &budget);
    }
    if (status != ST_OK) {
        return status;
    }
    mode_text = lex_find(pairs, "mode");
    if (mode_text == NULL || dom_mode(mode_text) < 0) {
        return ST_BAD_ARG;
    }
    status = ops_register(&g_reg, &g_jrn, id, dest, days, budget, dom_mode(mode_text), &trip);
    if (status != ST_OK) {
        return status;
    }
    printf("OK REGISTER id=%s mode=%s score=%" PRId64 "\n", trip.id,
           trip.mode == MODE_PAST ? "PAST" : "PLANNED", trip.score);
    return ST_OK;
}

static StatusCode do_update(const Pairs *pairs) {
    const char *id = lex_find(pairs, "id");
    int64_t days = 0;
    int64_t budget = 0;
    Trip trip;
    StatusCode status = ST_OK;
    if (id == NULL) {
        return ST_BAD_ARG;
    }
    status = need_int(pairs, "days", DAYS_MIN, DAYS_MAX, &days);
    if (status == ST_OK) {
        status = need_int(pairs, "budget", BUDGET_MIN, BUDGET_MAX, &budget);
    }
    if (status != ST_OK) {
        return status;
    }
    status = ops_update(&g_reg, &g_jrn, id, days, budget, &trip);
    if (status != ST_OK) {
        return status;
    }
    printf("OK UPDATE id=%s days=%" PRId64 " budget=%" PRId64 " score=%" PRId64 "\n",
           trip.id, trip.days, trip.budget, trip.score);
    return ST_OK;
}

static StatusCode do_remove(const Pairs *pairs) {
    const char *id = lex_find(pairs, "id");
    Trip trip;
    StatusCode status = ST_OK;
    if (id == NULL) {
        return ST_BAD_ARG;
    }
    status = ops_remove(&g_reg, &g_jrn, id, &trip);
    if (status != ST_OK) {
        return status;
    }
    printf("OK REMOVE id=%s removed=1\n", trip.id);
    return ST_OK;
}

static StatusCode optional_int(const Pairs *pairs, const char *key, int64_t low,
                               int64_t high, bool *has, int64_t *out) {
    const char *text = lex_find(pairs, key);
    StatusCode status = ST_OK;
    if (text == NULL) {
        return ST_OK;
    }
    status = lex_int(text, low, high, out);
    if (status == ST_OK) {
        *has = true;
    }
    return status;
}

static StatusCode do_filter(const Pairs *pairs) {
    FilterSpec spec;
    int64_t limit = -1;
    const char *text = NULL;
    const char *sort_key = NULL;
    const char *order = NULL;
    int count = 0;
    int index = 0;
    char line[256];
    memset(&spec, 0, sizeof(spec));
    if ((text = lex_find(pairs, "mode")) != NULL) {
        if (dom_mode(text) < 0) {
            return ST_BAD_ARG;
        }
        spec.has_mode = true;
        spec.mode = dom_mode(text);
    }
    {
        StatusCode status = optional_int(pairs, "min_days", 0, DAYS_MAX,
                                         &spec.has_min_days, &spec.min_days);
        if (status == ST_OK) {
            status = optional_int(pairs, "max_days", 0, DAYS_MAX,
                                  &spec.has_max_days, &spec.max_days);
        }
        if (status == ST_OK) {
            status = optional_int(pairs, "min_score", 0, SCORE_CAP,
                                  &spec.has_min_score, &spec.min_score);
        }
        if (status != ST_OK) {
            return status;
        }
    }
    if ((text = lex_find(pairs, "limit")) != NULL && lex_int(text, 1, 100, &limit) != ST_OK) {
        return ST_RANGE;
    }
    sort_key = lex_find(pairs, "sort");
    if (sort_key == NULL) {
        sort_key = "id";
    }
    if (lex_choice(sort_key, SORT_KEYS, 4) != ST_OK) {
        return ST_BAD_ARG;
    }
    order = lex_find(pairs, "order");
    if (order == NULL) {
        order = "asc";
    }
    if (lex_choice(order, ORDERS, 2) != ST_OK) {
        return ST_BAD_ARG;
    }
    count = srch_select(&g_reg, &spec, sort_key, strcmp(order, "desc") == 0, limit,
                        g_rows, REG_MAX);
    printf("RESULT count=%d\n", count);
    for (index = 0; index < count; index++) {
        met_render_row(&g_rows[index], line, sizeof(line));
        printf("%s\n", line);
    }
    return ST_OK;
}

static StatusCode do_leaderboard(const Pairs *pairs) {
    int64_t top = 5;
    const char *text = lex_find(pairs, "top");
    int count = 0;
    int index = 0;
    if (text != NULL && lex_int(text, 1, 100, &top) != ST_OK) {
        return ST_RANGE;
    }
    count = srch_leaderboard(&g_reg, top, g_rows, REG_MAX);
    printf("BOARD count=%d\n", count);
    for (index = 0; index < count; index++) {
        printf("RANK pos=%d id=%s score=%" PRId64 "\n", index + 1, g_rows[index].id,
               g_rows[index].score);
    }
    return ST_OK;
}

static StatusCode do_rollback(const Pairs *pairs) {
    int64_t count = 0;
    StatusCode status = need_int(pairs, "n", 1, JOURNAL_LIMIT, &count);
    if (status != ST_OK) {
        return status;
    }
    status = ops_rollback(&g_reg, &g_jrn, count);
    if (status != ST_OK) {
        return status;
    }
    printf("OK ROLLBACK n=%" PRId64 " left=%d\n", count, g_jrn.count);
    return ST_OK;
}

static StatusCode do_report(void) {
    int64_t fields[10];
    char line[512];
    met_summarize(&g_reg, fields);
    met_render_report(fields, line, sizeof(line));
    printf("%s\n", line);
    return ST_OK;
}

static StatusCode dispatch(char **tokens, int count, bool *stop) {
    const char *name = NULL;
    const char *const *keys = NULL;
    int key_count = 0;
    StatusCode status = ST_OK;
    Pairs pairs;
    name = lex_command(tokens, count, &status);
    if (name == NULL) {
        return status;
    }
    if (strcmp(name, "EXIT") == 0 || strcmp(name, "QUIT") == 0) {
        if (count > 1) {
            return ST_SYNTAX;
        }
        *stop = true;
        return ST_OK;
    }
    if (strcmp(name, "REGISTER") == 0) {
        keys = REG_KEYS;
        key_count = 5;
    } else if (strcmp(name, "UPDATE") == 0) {
        keys = UPD_KEYS;
        key_count = 3;
    } else if (strcmp(name, "REMOVE") == 0) {
        keys = ID_KEYS;
        key_count = 1;
    } else if (strcmp(name, "ROLLBACK") == 0) {
        keys = N_KEYS;
        key_count = 1;
    } else if (strcmp(name, "FILTER") == 0) {
        keys = FILTER_KEYS;
        key_count = 7;
    } else if (strcmp(name, "LEADERBOARD") == 0) {
        keys = TOP_KEYS;
        key_count = 1;
    } else {
        keys = N_KEYS;
        key_count = 0;
    }
    status = lex_pairs(tokens, count, keys, key_count, &pairs);
    if (status != ST_OK) {
        return status;
    }
    if (strcmp(name, "REGISTER") == 0) {
        return do_register(&pairs);
    }
    if (strcmp(name, "UPDATE") == 0) {
        return do_update(&pairs);
    }
    if (strcmp(name, "REMOVE") == 0) {
        return do_remove(&pairs);
    }
    if (strcmp(name, "ROLLBACK") == 0) {
        return do_rollback(&pairs);
    }
    if (strcmp(name, "FILTER") == 0) {
        return do_filter(&pairs);
    }
    if (strcmp(name, "LEADERBOARD") == 0) {
        return do_leaderboard(&pairs);
    }
    return do_report();
}

const char *st_code(StatusCode status) {
    switch (status) {
        case ST_CMD:
            return "CMD";
        case ST_SYNTAX:
            return "SYNTAX";
        case ST_BAD_ARG:
            return "ARG";
        case ST_TYPE:
            return "TYPE";
        case ST_RANGE:
            return "RANGE";
        case ST_DUP:
            return "DUP";
        case ST_NOT_FOUND:
            return "NOTFOUND";
        case ST_POLICY:
            return "POLICY";
        case ST_EMPTY:
            return "EMPTY";
        default:
            return "OK";
    }
}

int run_stream(void) {
    char line[300];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[LEX_MAX_TOKENS];
        int count = 0;
        bool stop = false;
        StatusCode status = ST_OK;
        count = lex_split(line, tokens, LEX_MAX_TOKENS);
        if (count < 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (count == 0) {
            continue;
        }
        status = dispatch(tokens, count, &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", st_code(status));
        }
        if (stop) {
            break;
        }
    }
    return 0;
}

int main(void) {
    int status = run_stream();
    return status;
}
