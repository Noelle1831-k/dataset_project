#include "common.h"

typedef struct {
    Registry reg;
    Journal jrn;
    OperationEngine eng;
} LabApp;

typedef int (*CommandHandler)(LabApp *app, const TokenList *tokens, OutLines *out,
                              Ctx *ctx);

static int cmd_register(LabApp *app, const TokenList *tokens, OutLines *out,
                        Ctx *ctx) {
    char sid[MAX_ID_LEN + 1];
    DomId domain;
    InsId instrument;
    int64_t calibration;
    if (lex_expect(tokens, 5, ctx) != 0) {
        return -1;
    }
    if (lex_ident(tokens->tokens[1], ctx, sid) != 0) {
        return -1;
    }
    if (dom_lookup_domain(tokens->tokens[2], &domain) != 0) {
        return ctx_fail(ctx, ST_BAD_ARG, "BAD_DOMAIN");
    }
    if (dom_lookup_instrument(tokens->tokens[3], &instrument) != 0) {
        return ctx_fail(ctx, ST_BAD_ARG, "BAD_INSTRUMENT");
    }
    if (lex_bounded_int(tokens->tokens[4], 0, CALIBRATION_HIGH, "RANGE", ctx,
                        &calibration) != 0) {
        return -1;
    }
    return ops_register(&app->eng, sid, domain, instrument, calibration, out, ctx);
}

static int cmd_measure(LabApp *app, const TokenList *tokens, OutLines *out,
                       Ctx *ctx) {
    char sid[MAX_ID_LEN + 1];
    int64_t value;
    if (lex_expect(tokens, 3, ctx) != 0) {
        return -1;
    }
    if (lex_ident(tokens->tokens[1], ctx, sid) != 0) {
        return -1;
    }
    if (lex_bounded_int(tokens->tokens[2], TRIAL_LOW, TRIAL_HIGH, "RANGE", ctx,
                        &value) != 0) {
        return -1;
    }
    return ops_measure(&app->eng, sid, value, out, ctx);
}

static int cmd_amend(LabApp *app, const TokenList *tokens, OutLines *out, Ctx *ctx) {
    char sid[MAX_ID_LEN + 1];
    int64_t index;
    int64_t value;
    if (lex_expect(tokens, 4, ctx) != 0) {
        return -1;
    }
    if (lex_ident(tokens->tokens[1], ctx, sid) != 0) {
        return -1;
    }
    if (lex_bounded_int(tokens->tokens[2], 1, MAX_TRIALS, "RANGE", ctx, &index) != 0) {
        return -1;
    }
    if (lex_bounded_int(tokens->tokens[3], TRIAL_LOW, TRIAL_HIGH, "RANGE", ctx,
                        &value) != 0) {
        return -1;
    }
    return ops_amend(&app->eng, sid, index, value, out, ctx);
}

static int cmd_discard(LabApp *app, const TokenList *tokens, OutLines *out,
                       Ctx *ctx) {
    char sid[MAX_ID_LEN + 1];
    if (lex_expect(tokens, 2, ctx) != 0) {
        return -1;
    }
    if (lex_ident(tokens->tokens[1], ctx, sid) != 0) {
        return -1;
    }
    return ops_discard(&app->eng, sid, out, ctx);
}

static int cmd_rollback(LabApp *app, const TokenList *tokens, OutLines *out,
                        Ctx *ctx) {
    int64_t steps;
    if (lex_expect(tokens, 2, ctx) != 0) {
        return -1;
    }
    if (lex_bounded_int(tokens->tokens[1], 1, JOURNAL_DEPTH, "RANGE", ctx,
                        &steps) != 0) {
        return -1;
    }
    return ops_rollback(&app->eng, steps, out, ctx);
}

static int cmd_scan(LabApp *app, const TokenList *tokens, OutLines *out, Ctx *ctx) {
    DomId domain;
    int64_t low;
    int64_t high;
    RowSet rows;
    if (lex_expect(tokens, 4, ctx) != 0) {
        return -1;
    }
    if (dom_lookup_domain(tokens->tokens[1], &domain) != 0) {
        return ctx_fail(ctx, ST_BAD_ARG, "BAD_DOMAIN");
    }
    if (lex_bounded_int(tokens->tokens[2], 0, CALIBRATION_HIGH, "RANGE", ctx,
                        &low) != 0) {
        return -1;
    }
    if (lex_bounded_int(tokens->tokens[3], 0, CALIBRATION_HIGH, "RANGE", ctx,
                        &high) != 0) {
        return -1;
    }
    if (low > high) {
        return ctx_fail(ctx, ST_BAD_ARG, "RANGE");
    }
    srch_scan(&app->reg, domain, low, high, &rows);
    out_add(out, "SCAN %d", rows.count);
    for (int index = 0; index < rows.count; ++index) {
        met_scan_row(out, &app->reg.state.sessions[rows.indices[index]]);
    }
    return 0;
}

static int cmd_rank(LabApp *app, const TokenList *tokens, OutLines *out, Ctx *ctx) {
    int64_t limit;
    RowSet rows;
    if (lex_expect(tokens, 2, ctx) != 0) {
        return -1;
    }
    if (lex_bounded_int(tokens->tokens[1], 1, RANK_LIMIT, "RANGE", ctx, &limit) != 0) {
        return -1;
    }
    srch_rank(&app->reg, limit, &rows);
    out_add(out, "RANK %d", rows.count);
    for (int index = 0; index < rows.count; ++index) {
        met_rank_row(out, index + 1, &app->reg.state.sessions[rows.indices[index]]);
    }
    return 0;
}

static int cmd_stats(LabApp *app, const TokenList *tokens, OutLines *out, Ctx *ctx) {
    if (lex_expect(tokens, 1, ctx) != 0) {
        return -1;
    }
    met_stats(out, &app->reg);
    return 0;
}

typedef struct {
    const char *verb;
    CommandHandler run;
} CommandEntry;

static const CommandEntry kTable[] = {
    {"REGISTER", cmd_register},
    {"MEASURE", cmd_measure},
    {"AMEND", cmd_amend},
    {"DISCARD", cmd_discard},
    {"ROLLBACK", cmd_rollback},
    {"SCAN", cmd_scan},
    {"RANK", cmd_rank},
    {"STATS", cmd_stats},
};

static void cli_upper(char *text) {
    for (int index = 0; text[index] != '\0'; ++index) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}

static bool cli_line(LabApp *app, const char *raw) {
    TokenList tokens;
    char verb[MAX_TOKEN_LEN];
    Ctx ctx;
    OutLines out;
    lex_split(raw, &tokens);
    if (tokens.count == 0) {
        return true;
    }
    memcpy(verb, tokens.tokens[0], strlen(tokens.tokens[0]) + 1);
    cli_upper(verb);
    if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
        return false;
    }
    for (size_t index = 0; index < sizeof(kTable) / sizeof(kTable[0]); ++index) {
        if (strcmp(verb, kTable[index].verb) != 0) {
            continue;
        }
        ctx_init(&ctx);
        out_init(&out);
        if (kTable[index].run(app, &tokens, &out, &ctx) != 0) {
            printf("ERR %s\n", ctx.code);
            return true;
        }
        for (int line = 0; line < out.count; ++line) {
            printf("%s\n", out.lines[line]);
        }
        return true;
    }
    printf("ERR UNKNOWN_CMD\n");
    return true;
}

int main(void) {
    LabApp app;
    char line[1024];
    reg_init(&app.reg);
    jrn_init(&app.jrn);
    app.eng.reg = &app.reg;
    app.eng.jrn = &app.jrn;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
            line[length - 1] = '\0';
            length -= 1;
        }
        if (!cli_line(&app, line)) {
            break;
        }
    }
    jrn_free(&app.jrn);
    return 0;
}
