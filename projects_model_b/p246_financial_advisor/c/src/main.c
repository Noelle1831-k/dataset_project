#include "common.h"

static const char *const K_REGISTER[] = {"client", "name", "budget", "risk"};
static const char *const K_ADVISE[] = {"client", "product", "amount"};
static const char *const K_REPORT[] = {"client"};
static const char *const K_FILTER[] = {"risk", "min_budget", "max_budget",
                                       "product", "sort", "limit"};
static const char *const K_LEADERBOARD[] = {"k"};
static const char *const K_ROLLBACK[] = {"steps"};

typedef struct {
    const char *name;
    const char *const *keys;
    int nkeys;
} CommandSpec;

static const CommandSpec COMMANDS[] = {
    {"REGISTER", K_REGISTER, 4},
    {"ADVISE", K_ADVISE, 3},
    {"REPORT", K_REPORT, 1},
    {"FILTER", K_FILTER, 6},
    {"LEADERBOARD", K_LEADERBOARD, 1},
    {"ROLLBACK", K_ROLLBACK, 1},
    {"EXIT", NULL, 0},
    {"QUIT", NULL, 0},
};

static const CommandSpec *find_spec(const char *name) {
    size_t total = sizeof(COMMANDS) / sizeof(COMMANDS[0]);
    for (size_t i = 0; i < total; i += 1) {
        if (strcmp(COMMANDS[i].name, name) == 0) {
            return &COMMANDS[i];
        }
    }
    return NULL;
}

static StatusCode handle_filter(Advisor *advisor, const FieldMap *fields, Result *result) {
    FilterSpec spec;
    memset(&spec, 0, sizeof(spec));
    strcpy(spec.sort, "id");
    const char *text = lex_get(fields, "risk");
    if (text != NULL) {
        spec.risk = dom_risk_index(text);
        if (spec.risk < 0) {
            return ST_BAD_ARG;
        }
        spec.has_risk = 1;
    }
    text = lex_get(fields, "product");
    if (text != NULL) {
        spec.product = dom_product_index(text);
        if (spec.product < 0) {
            return ST_PRODUCT;
        }
        spec.has_product = 1;
    }
    int64_t value = 0;
    text = lex_get(fields, "min_budget");
    if (text != NULL) {
        if (lex_int(text, 0, MAX_BUDGET, &value) != ST_OK) {
            return ST_BAD_ARG;
        }
        spec.min_budget = value;
        spec.has_min = 1;
    }
    text = lex_get(fields, "max_budget");
    if (text != NULL) {
        if (lex_int(text, 0, MAX_BUDGET, &value) != ST_OK) {
            return ST_BAD_ARG;
        }
        spec.max_budget = value;
        spec.has_max = 1;
    }
    if (spec.has_min && spec.has_max && spec.min_budget > spec.max_budget) {
        return ST_BAD_ARG;
    }
    text = lex_get(fields, "sort");
    if (text != NULL) {
        if (strcmp(text, "id") != 0 && strcmp(text, "budget") != 0 &&
            strcmp(text, "score") != 0) {
            return ST_BAD_ARG;
        }
        strcpy(spec.sort, text);
    }
    text = lex_get(fields, "limit");
    if (text != NULL) {
        if (lex_int(text, 1, 1000, &value) != ST_OK) {
            return ST_BAD_ARG;
        }
        spec.limit = (int)value;
        spec.has_limit = 1;
    }
    Client *rows[MAX_CLIENTS];
    int count = srch_filter(&advisor->reg, &spec, rows, MAX_CLIENTS);
    if (count == 0) {
        res_push(result, "EMPTY");
    }
    for (int i = 0; i < count; i += 1) {
        char buffer[MAX_LINE];
        met_client_line(rows[i], buffer, sizeof(buffer));
        res_push(result, "%s", buffer);
    }
    res_push(result, "COUNT %d", count);
    return ST_OK;
}

static StatusCode handle_leaderboard(Advisor *advisor, const FieldMap *fields,
                                     Result *result) {
    int64_t k = 10;
    const char *text = lex_get(fields, "k");
    if (text != NULL && lex_int(text, 1, 1000, &k) != ST_OK) {
        return ST_BAD_ARG;
    }
    Client *rows[MAX_CLIENTS];
    int count = srch_top(&advisor->reg, (int)k, rows, MAX_CLIENTS);
    if (count == 0) {
        res_push(result, "EMPTY");
    }
    for (int i = 0; i < count; i += 1) {
        res_push(result, "RANK %d %s %" PRId64, i + 1, rows[i]->cid, dom_score(rows[i]));
    }
    Client *all[MAX_CLIENTS];
    int total = reg_ordered(&advisor->reg, all, MAX_CLIENTS);
    ScoreStats stats;
    met_stats(all, total, &stats);
    char buffer[MAX_LINE];
    met_stats_line(&stats, buffer, sizeof(buffer));
    res_push(result, "%s", buffer);
    res_push(result, "COUNT %d", count);
    return ST_OK;
}

static StatusCode handle_command(Advisor *advisor, const char *command,
                                 const FieldMap *fields, Result *result, int *stop) {
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (fields->count != 0) {
            return ST_SYNTAX;
        }
        res_push(result, "BYE");
        *stop = 1;
        return ST_OK;
    }
    if (strcmp(command, "REGISTER") == 0) {
        if (lex_require(fields, K_REGISTER, 4) != ST_OK) {
            return ST_SYNTAX;
        }
        return ops_register(advisor, fields, result);
    }
    if (strcmp(command, "ADVISE") == 0) {
        if (lex_require(fields, K_ADVISE, 3) != ST_OK) {
            return ST_SYNTAX;
        }
        return ops_advise(advisor, fields, result);
    }
    if (strcmp(command, "REPORT") == 0) {
        const char *cid = lex_get(fields, "client");
        if (cid == NULL || lex_ident(cid, MAX_ID_LEN, 0) != ST_OK) {
            return ST_SYNTAX;
        }
        Client *client = reg_find(&advisor->reg, cid);
        if (client == NULL) {
            return ST_NOT_FOUND;
        }
        met_report(client, result);
        return ST_OK;
    }
    if (strcmp(command, "FILTER") == 0) {
        return handle_filter(advisor, fields, result);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return handle_leaderboard(advisor, fields, result);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        int64_t steps = 1;
        const char *text = lex_get(fields, "steps");
        if (text != NULL && lex_int(text, 1, 1000, &steps) != ST_OK) {
            return ST_BAD_ARG;
        }
        if (jrn_empty(&advisor->journal)) {
            return ST_EMPTY;
        }
        int reverted = jrn_rollback(&advisor->journal, &advisor->reg, (int)steps);
        res_push(result, "OK ROLLBACK reverted=%d remaining=%d", reverted,
                 jrn_size(&advisor->journal));
        return ST_OK;
    }
    return ST_SYNTAX;
}

static int line_is_blank(const char *line) {
    for (size_t i = 0; line[i] != '\0'; i += 1) {
        if (!isspace((unsigned char)line[i])) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    Advisor advisor;
    reg_init(&advisor.reg);
    jrn_init(&advisor.journal);
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (line_is_blank(line)) {
            continue;
        }
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int ntok = 0;
        if (lex_split(line, tokens, MAX_TOKENS, &ntok) != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        char command[32];
        if (lex_command(tokens, ntok, command, sizeof(command)) != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        const CommandSpec *spec = find_spec(command);
        if (spec == NULL) {
            printf("ERR SYNTAX\n");
            continue;
        }
        FieldMap fields;
        if (lex_fields(tokens + 1, ntok - 1, spec->keys, spec->nkeys, &fields) != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        Result result;
        res_init(&result);
        int stop = 0;
        StatusCode status = handle_command(&advisor, command, &fields, &result, &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", met_status_text(status));
        } else {
            for (int i = 0; i < result.nlines; i += 1) {
                printf("%s\n", result.lines[i]);
            }
        }
        if (stop) {
            break;
        }
    }
    jrn_free(&advisor.journal);
    return 0;
}
