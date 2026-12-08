#include "common.h"

static void run_filter(const TokenList *tokens, Registry *reg, Output *out) {
    if (!lex_token_count(tokens, 4)) {
        out_error(out, "SYNTAX");
        return;
    }
    const char *role = tokens->parts[1];
    if (strcmp(role, "ALL") != 0 && !dom_is_role(role)) {
        out_error(out, "BAD_ARG");
        return;
    }
    int64_t min_power = 0;
    int64_t max_cost = 0;
    if (!lex_decode_int(tokens->parts[2], 0, 100, &min_power)
            || !lex_decode_int(tokens->parts[3], 0, 999, &max_cost)) {
        out_error(out, "BAD_ARG");
        return;
    }
    CharacterClass entries[MAX_ENTITIES];
    int count = srch_filter(reg, role, min_power, max_cost, entries, MAX_ENTITIES);
    met_render_filter(out, entries, count);
}

static void run_leaderboard(const TokenList *tokens, Registry *reg, Output *out) {
    if (!lex_token_count(tokens, 2)) {
        out_error(out, "SYNTAX");
        return;
    }
    int64_t limit = 0;
    if (!lex_decode_int(tokens->parts[1], 1, 1000, &limit)) {
        out_error(out, "BAD_ARG");
        return;
    }
    CharacterClass entries[MAX_ENTITIES];
    int count = srch_leaderboard(reg, limit, entries, MAX_ENTITIES);
    met_render_leaderboard(out, entries, count);
}

static void run_recommend(const TokenList *tokens, Registry *reg, Output *out) {
    if (!lex_token_count(tokens, 2)) {
        out_error(out, "SYNTAX");
        return;
    }
    int64_t budget = 0;
    if (!lex_decode_int(tokens->parts[1], 1, MAX_BUDGET_VALUE, &budget)) {
        out_error(out, "BAD_ARG");
        return;
    }
    Recommendation result = srch_recommend(reg, budget);
    met_render_recommendation(out, &result);
}

static void dispatch(const TokenList *tokens, Registry *reg,
                     JournalLog *journal, Output *out) {
    char command[MAX_TOKEN_TEXT];
    lex_command(tokens, command, sizeof(command));
    if (strcmp(command, "REGISTER") == 0) {
        ops_register(reg, journal, tokens, out);
    } else if (strcmp(command, "UPDATE") == 0) {
        ops_update(reg, journal, tokens, out);
    } else if (strcmp(command, "REMOVE") == 0) {
        ops_remove(reg, journal, tokens, out);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(reg, journal, tokens, out);
    } else if (strcmp(command, "FILTER") == 0) {
        run_filter(tokens, reg, out);
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        run_leaderboard(tokens, reg, out);
    } else if (strcmp(command, "RECOMMEND") == 0) {
        run_recommend(tokens, reg, out);
    } else if (strcmp(command, "REPORT") == 0) {
        if (lex_token_count(tokens, 1)) {
            met_render_report(out, reg);
        } else {
            out_error(out, "SYNTAX");
        }
    } else {
        out_error(out, "SYNTAX");
    }
}

int main(void) {
    Registry reg;
    JournalLog journal;
    Output out;
    reg_init(&reg);
    jrn_init(&journal);
    char raw[MAX_LINE];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        TokenList tokens;
        lex_split(raw, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        char command[MAX_TOKEN_TEXT];
        lex_command(&tokens, command, sizeof(command));
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (!lex_token_count(&tokens, 1)) {
                out_clear(&out);
                out_error(&out, "SYNTAX");
                for (int i = 0; i < out.count; i++) {
                    printf("%s\n", out.lines[i]);
                }
                continue;
            }
            break;
        }
        out_clear(&out);
        dispatch(&tokens, &reg, &journal, &out);
        for (int i = 0; i < out.count; i++) {
            printf("%s\n", out.lines[i]);
        }
    }
    jrn_dispose(&journal);
    return 0;
}
