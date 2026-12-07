#include "common.h"

static void strip_command(const TokenList *source, TokenList *args) {
    args->count = source->count - 1;
    for (int index = 0; index < args->count; index++) {
        snprintf(args->tokens[index], WR_TOKEN_LEN, "%s",
                 source->tokens[index + 1]);
    }
}

static StatusCode dispatch(Registry *reg, Journal *jrn,
                           const TokenList *tokens) {
    const char *command = tokens->tokens[0];
    TokenList args;
    strip_command(tokens, &args);
    OpResult result;
    StatusCode status = ST_UNKNOWN;
    if (strcmp(command, "REGISTER") == 0) {
        status = ops_register(reg, jrn, &args, &result);
    } else if (strcmp(command, "RECRUIT") == 0) {
        status = ops_recruit(reg, jrn, &args, &result);
    } else if (strcmp(command, "UPGRADE") == 0) {
        status = ops_upgrade(reg, jrn, &args, &result);
    } else if (strcmp(command, "MARCH") == 0) {
        status = ops_march(reg, jrn, &args, &result);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        status = ops_rollback(reg, jrn, &args, &result);
    } else if (strcmp(command, "FILTER") == 0) {
        if (args.count != 2) {
            return ST_BAD_ARG;
        }
        Terrain terrain;
        if (!lex_parse_terrain(args.tokens[0], &terrain)) {
            return ST_BAD_TERRAIN;
        }
        int64_t minimum = 0;
        if (!lex_parse_i64(args.tokens[1], &minimum)) {
            return ST_BAD_ARG;
        }
        if (!lex_in_range(minimum, 0, 100000000)) {
            return ST_BAD_RANGE;
        }
        Warlord rows[WR_CAPACITY];
        int count = srch_filter(reg, terrain, minimum, rows, WR_CAPACITY);
        met_render_filter(rows, count);
        return ST_OK;
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        if (args.count != 1) {
            return ST_BAD_ARG;
        }
        int64_t limit = 0;
        if (!lex_parse_i64(args.tokens[0], &limit)) {
            return ST_BAD_ARG;
        }
        if (!lex_in_range(limit, 1, 10)) {
            return ST_BAD_RANGE;
        }
        Warlord rows[WR_CAPACITY];
        int count = srch_leaderboard(reg, (int)limit, rows, WR_CAPACITY);
        met_render_leaderboard(reg, rows, count);
        return ST_OK;
    }
    if (status == ST_OK) {
        printf("%s\n", result.line);
    }
    return status;
}

int main(void) {
    Registry reg;
    Journal jrn;
    reg_init(&reg);
    jrn_init(&jrn);
    char input[1024];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        TokenList tokens;
        lex_tokenize(input, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (strcmp(tokens.tokens[0], "EXIT") == 0
            || strcmp(tokens.tokens[0], "QUIT") == 0) {
            break;
        }
        StatusCode status = dispatch(&reg, &jrn, &tokens);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
        }
    }
    return 0;
}
