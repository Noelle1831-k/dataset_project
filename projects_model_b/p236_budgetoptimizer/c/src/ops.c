#include "common.h"

static const char *const ROLLBACK_KEYS[] = {"steps"};

typedef int (*Handler)(Engine *, char args[][P236_MAX_TOKEN], int nargs,
                       char out[][P236_MAX_LINE], int cap, LexCode *err);

static int op_category(Engine *engine, char args[][P236_MAX_TOKEN], int nargs,
                       char out[][P236_MAX_LINE], int cap, LexCode *err) {
    if (nargs != 2) {
        *err = LEX_SYNTAX;
        return -1;
    }
    char name[P236_MAX_NAME];
    LexCode code = lex_parse_name(args[0], name);
    if (code != LEX_OK) {
        *err = code;
        return -1;
    }
    int64_t budget = 0;
    code = lex_parse_int(args[1], 0, P236_MAX_BUDGET, &budget);
    if (code != LEX_OK) {
        *err = code;
        return -1;
    }
    if (reg_contains(&engine->repo, name)) {
        *err = LEX_DUP;
        return -1;
    }
    (void)cap;
    jrn_record(&engine->journal, "CATEGORY", name, NULL, engine->income,
               engine->income_entries);
    Category category;
    memset(&category, 0, sizeof(category));
    snprintf(category.name, sizeof(category.name), "%s", name);
    category.budget = budget;
    reg_add(&engine->repo, &category);
    snprintf(out[0], P236_MAX_LINE, "OK CATEGORY name=%s budget=%" PRId64, name, budget);
    return 1;
}

static int op_expense(Engine *engine, char args[][P236_MAX_TOKEN], int nargs,
                      char out[][P236_MAX_LINE], int cap, LexCode *err) {
    if (nargs != 3) {
        *err = LEX_SYNTAX;
        return -1;
    }
    char name[P236_MAX_NAME];
    LexCode code = lex_parse_name(args[0], name);
    if (code != LEX_OK) {
        *err = code;
        return -1;
    }
    int64_t amount = 0;
    int64_t day = 0;
    code = lex_parse_int(args[1], 1, P236_MAX_EXPENSE, &amount);
    if (code != LEX_OK) {
        *err = code;
        return -1;
    }
    code = lex_parse_int(args[2], 1, 31, &day);
    if (code != LEX_OK) {
        *err = code;
        return -1;
    }
    Category *category = reg_require(&engine->repo, name);
    if (category == NULL) {
        *err = LEX_UNKNOWN;
        return -1;
    }
    Snapshot before;
    dom_snapshot_of(category, &before);
    jrn_record(&engine->journal, "EXPENSE", name, &before, engine->income,
               engine->income_entries);
    category->spent += amount;
    category->count += 1;
    (void)cap;
    snprintf(out[0], P236_MAX_LINE,
             "OK EXPENSE name=%s amount=%" PRId64 " day=%" PRId64 " spent=%" PRId64
             " remaining=%" PRId64 " status=%s",
             name, amount, day, category->spent,
             dom_remaining_of(category->spent, category->budget),
             dom_status_of(category->spent, category->budget));
    return 1;
}

static int op_income(Engine *engine, char args[][P236_MAX_TOKEN], int nargs,
                     char out[][P236_MAX_LINE], int cap, LexCode *err) {
    if (nargs != 1) {
        *err = LEX_SYNTAX;
        return -1;
    }
    int64_t amount = 0;
    LexCode code = lex_parse_int(args[0], 1, P236_MAX_INCOME, &amount);
    if (code != LEX_OK) {
        *err = code;
        return -1;
    }
    jrn_record(&engine->journal, "INCOME", "", NULL, engine->income,
               engine->income_entries);
    engine->income += amount;
    engine->income_entries += 1;
    (void)cap;
    snprintf(out[0], P236_MAX_LINE, "OK INCOME total=%" PRId64 " entries=%" PRId64,
             engine->income, engine->income_entries);
    return 1;
}

static int op_update(Engine *engine, char args[][P236_MAX_TOKEN], int nargs,
                     char out[][P236_MAX_LINE], int cap, LexCode *err) {
    if (nargs != 2) {
        *err = LEX_SYNTAX;
        return -1;
    }
    char name[P236_MAX_NAME];
    LexCode code = lex_parse_name(args[0], name);
    if (code != LEX_OK) {
        *err = code;
        return -1;
    }
    int64_t budget = 0;
    code = lex_parse_int(args[1], 0, P236_MAX_BUDGET, &budget);
    if (code != LEX_OK) {
        *err = code;
        return -1;
    }
    Category *category = reg_require(&engine->repo, name);
    if (category == NULL) {
        *err = LEX_UNKNOWN;
        return -1;
    }
    Snapshot before;
    dom_snapshot_of(category, &before);
    jrn_record(&engine->journal, "UPDATE", name, &before, engine->income,
               engine->income_entries);
    category->budget = budget;
    (void)cap;
    snprintf(out[0], P236_MAX_LINE, "OK UPDATE name=%s budget=%" PRId64
                                    " spent=%" PRId64 " status=%s",
             name, budget, category->spent,
             dom_status_of(category->spent, category->budget));
    return 1;
}

static int op_remove(Engine *engine, char args[][P236_MAX_TOKEN], int nargs,
                     char out[][P236_MAX_LINE], int cap, LexCode *err) {
    if (nargs != 1) {
        *err = LEX_SYNTAX;
        return -1;
    }
    char name[P236_MAX_NAME];
    LexCode code = lex_parse_name(args[0], name);
    if (code != LEX_OK) {
        *err = code;
        return -1;
    }
    Category *category = reg_require(&engine->repo, name);
    if (category == NULL) {
        *err = LEX_UNKNOWN;
        return -1;
    }
    Snapshot before;
    dom_snapshot_of(category, &before);
    jrn_record(&engine->journal, "REMOVE", name, &before, engine->income,
               engine->income_entries);
    reg_drop(&engine->repo, name);
    (void)cap;
    snprintf(out[0], P236_MAX_LINE, "OK REMOVE name=%s cats=%d", name,
             (int)reg_count(&engine->repo));
    return 1;
}

static int op_filter(Engine *engine, char args[][P236_MAX_TOKEN], int nargs,
                     char out[][P236_MAX_LINE], int cap, LexCode *err) {
    return srch_filter(&engine->repo, args, nargs, out, cap, err);
}

static int op_leaderboard(Engine *engine, char args[][P236_MAX_TOKEN], int nargs,
                          char out[][P236_MAX_LINE], int cap, LexCode *err) {
    return srch_leaderboard(&engine->repo, args, nargs, out, cap, err);
}

static int op_report(Engine *engine, char args[][P236_MAX_TOKEN], int nargs,
                     char out[][P236_MAX_LINE], int cap, LexCode *err) {
    (void)args;
    if (nargs != 0) {
        *err = LEX_ARG;
        return -1;
    }
    return met_build_report(engine, out, cap);
}

static int op_rollback(Engine *engine, char args[][P236_MAX_TOKEN], int nargs,
                       char out[][P236_MAX_LINE], int cap, LexCode *err) {
    Options opts;
    LexCode code = lex_split_options(args, nargs, ROLLBACK_KEYS, 1, &opts);
    if (code != LEX_OK) {
        *err = code;
        return -1;
    }
    if (!lex_has_option(&opts, "steps")) {
        *err = LEX_ARG;
        return -1;
    }
    int64_t steps = 0;
    code = lex_parse_int(lex_option_value(&opts, "steps"), 1, 10000, &steps);
    if (code != LEX_OK) {
        *err = code;
        return -1;
    }
    if (steps > (int64_t)jrn_size(&engine->journal)) {
        *err = LEX_RANGE;
        return -1;
    }
    int64_t income = 0;
    int64_t income_entries = 0;
    jrn_rollback(&engine->journal, (size_t)steps, &engine->repo, &income,
                 &income_entries);
    engine->income = income;
    engine->income_entries = income_entries;
    (void)cap;
    snprintf(out[0], P236_MAX_LINE, "OK ROLLBACK steps=%" PRId64 " cats=%d income=%" PRId64,
             steps, (int)reg_count(&engine->repo), engine->income);
    return 1;
}

void ops_init(Engine *engine) {
    reg_init(&engine->repo);
    jrn_init(&engine->journal);
    engine->income = 0;
    engine->income_entries = 0;
}

void ops_free(Engine *engine) {
    reg_free(&engine->repo);
    jrn_free(&engine->journal);
}

int ops_dispatch(Engine *engine, const char *verb, char args[][P236_MAX_TOKEN],
                 int nargs, char out[][P236_MAX_LINE], int cap, LexCode *err) {
    static const struct {
        const char *verb;
        Handler handler;
    } TABLE[] = {
        {"CATEGORY", op_category},  {"EXPENSE", op_expense},
        {"INCOME", op_income},      {"UPDATE", op_update},
        {"REMOVE", op_remove},      {"FILTER", op_filter},
        {"LEADERBOARD", op_leaderboard}, {"REPORT", op_report},
        {"ROLLBACK", op_rollback},
    };
    int count = (int)(sizeof(TABLE) / sizeof(TABLE[0]));
    for (int index = 0; index < count; ++index) {
        if (strcmp(TABLE[index].verb, verb) == 0) {
            return TABLE[index].handler(engine, args, nargs, out, cap, err);
        }
    }
    *err = LEX_SYNTAX;
    return -1;
}
