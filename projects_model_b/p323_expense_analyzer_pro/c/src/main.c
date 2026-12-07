#include "common.h"

static StatusCode parse_scope(char *tokens[], int ntok, Scope *scope, const char **err) {
    int mask = 0;
    int i;
    dom_default_scope(scope);
    for (i = 0; i < ntok; i += 1) {
        char key[32];
        char value[64];
        int bit;
        if (lex_pair(tokens[i], key, sizeof(key), value, sizeof(value), err) != ST_OK) {
            return ST_BAD_ARG;
        }
        if (strcmp(key, "category") == 0) {
            bit = 1;
        } else if (strcmp(key, "day_min") == 0) {
            bit = 2;
        } else if (strcmp(key, "day_max") == 0) {
            bit = 4;
        } else if (strcmp(key, "min_cents") == 0) {
            bit = 8;
        } else if (strcmp(key, "max_cents") == 0) {
            bit = 16;
        } else if (strcmp(key, "horizon") == 0) {
            bit = 32;
        } else {
            *err = "BAD_KEY";
            return ST_BAD_ARG;
        }
        if ((mask & bit) != 0) {
            *err = "BAD_KEY";
            return ST_BAD_ARG;
        }
        mask |= bit;
        if (bit == 1) {
            if (lex_category(value, scope->category, err) != ST_OK) return ST_BAD_ARG;
            scope->has_category = 1;
        } else if (bit == 2) {
            if (lex_int(value, DAY_MIN, DAY_MAX, "BAD_DAY", &scope->day_min, err) != ST_OK) return ST_BAD_ARG;
        } else if (bit == 4) {
            if (lex_int(value, DAY_MIN, DAY_MAX, "BAD_DAY", &scope->day_max, err) != ST_OK) return ST_BAD_ARG;
        } else if (bit == 8) {
            if (lex_int(value, 0, AMOUNT_MAX, "BAD_AMOUNT", &scope->min_cents, err) != ST_OK) return ST_BAD_ARG;
        } else if (bit == 16) {
            if (lex_int(value, 0, AMOUNT_MAX, "BAD_AMOUNT", &scope->max_cents, err) != ST_OK) return ST_BAD_ARG;
        } else {
            if (lex_int(value, HORIZON_MIN, HORIZON_MAX, "BAD_NUMBER", &scope->horizon, err) != ST_OK) return ST_BAD_ARG;
        }
    }
    if (scope->day_min > scope->day_max || scope->min_cents > scope->max_cents) {
        *err = "BAD_RANGE";
        return ST_BAD_ARG;
    }
    return ST_OK;
}

static void build_report(Registry *reg, const Scope *scope) {
    Expense rows[MAX_RECORDS];
    char names[MAX_CATS][CAT_MAX];
    int64_t spent[MAX_CATS];
    Summary summary;
    int nrows;
    int ncats;
    int i;
    int64_t spend_total = 0;
    int64_t budget_total = 0;
    int64_t basis;
    int64_t projected;
    int64_t remaining;
    int64_t util;
    nrows = srch_filter(reg, scope, rows, MAX_RECORDS);
    met_summarize(rows, nrows, &summary);
    if (scope->has_category) {
        snprintf(names[0], CAT_MAX, "%s", scope->category);
        ncats = 1;
    } else {
        ncats = reg_categories(reg, names, MAX_CATS);
    }
    for (i = 0; i < ncats; i += 1) {
        int j;
        spent[i] = 0;
        for (j = 0; j < nrows; j += 1) {
            if (strcmp(rows[j].category, names[i]) == 0) {
                spent[i] += rows[j].cents;
            }
        }
        spend_total += spent[i];
        budget_total += reg_budget_of(reg, names[i]);
    }
    remaining = budget_total - spend_total;
    if (remaining < 0) {
        remaining = 0;
    }
    util = budget_total <= 0 ? 0 : spend_total * 10000 / budget_total;
    basis = srch_scan_days(rows, nrows);
    projected = basis == 0 ? 0 : summary.total * scope->horizon / basis;
    met_print_head(scope, &summary, spend_total, budget_total, remaining, util);
    for (i = 0; i < ncats; i += 1) {
        ops_policy_print(names[i], spent[i], reg_budget_of(reg, names[i]));
    }
    met_print_tail(scope, &summary, ncats, basis, projected);
}

static int run_cli(void) {
    static Registry reg;
    Snapshot *slots;
    Journal jrn;
    Engine engine;
    char line[LINE_CAP];
    char arena[ARENA_CAP];
    char *tokens[TOK_MAX];
    char verb[24];
    reg_init(&reg);
    slots = (Snapshot *)malloc(sizeof(Snapshot) * (size_t)MAX_JOURNAL);
    if (slots == NULL) {
        printf("ERR INTERNAL\n");
        return 0;
    }
    jrn_init(&jrn, slots, MAX_JOURNAL);
    engine.reg = &reg;
    engine.jrn = &jrn;
    while (fgets(line, LINE_CAP, stdin) != NULL) {
        size_t len = strlen(line);
        int ntok;
        const char *err = NULL;
        StatusCode st;
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[len - 1] = '\0';
            len -= 1;
        }
        ntok = lex_tokenize(line, arena, ARENA_CAP, tokens, TOK_MAX);
        if (ntok == 0 || tokens[0][0] == '#') {
            continue;
        }
        st = lex_verb(tokens[0], verb, sizeof(verb), &err);
        if (st != ST_OK) {
            printf("ERR %s\n", err);
            continue;
        }
        if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
            break;
        }
        if (strcmp(verb, "REGISTER") == 0) {
            st = ops_register(&engine, tokens, ntok, &err);
        } else if (strcmp(verb, "UPDATE") == 0) {
            st = ops_update(&engine, tokens, ntok, &err);
        } else if (strcmp(verb, "REMOVE") == 0) {
            st = ops_remove(&engine, tokens, ntok, &err);
        } else if (strcmp(verb, "BUDGET") == 0) {
            st = ops_budget(&engine, tokens, ntok, &err);
        } else if (strcmp(verb, "ROLLBACK") == 0) {
            st = ops_rollback(&engine, tokens, ntok, &err);
        } else if (strcmp(verb, "REPORT") == 0) {
            Scope scope;
            st = parse_scope(tokens + 1, ntok - 1, &scope, &err);
            if (st == ST_OK) {
                build_report(&reg, &scope);
            }
        } else {
            RankRow ranked[MAX_CATS];
            int64_t total = 0;
            int categories = 0;
            int64_t k = 0;
            int nrows;
            st = lex_arity(ntok, 2, &err);
            if (st == ST_OK) {
                st = lex_int(tokens[1], 1, K_MAX, "BAD_RANGE", &k, &err);
            }
            if (st == ST_OK) {
                nrows = srch_rank(&reg, (int)k, ranked, MAX_CATS, &total, &categories);
                met_print_leaderboard(ranked, nrows, total, categories, (int)k);
            }
        }
        if (st != ST_OK) {
            printf("ERR %s\n", err);
        }
    }
    free(slots);
    return 0;
}

int main(void) {
    return run_cli();
}
