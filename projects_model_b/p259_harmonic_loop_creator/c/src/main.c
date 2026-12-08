#include "common.h"

static Registry registry;
static Journal journal;

static StatusCode dispatch(char **tokens, int count, bool *stop) {
    *stop = false;
    if (!lex_arity(count, 1) && count < 1) {
        return ST_OK;
    }
    char command[16];
    snprintf(command, sizeof(command), "%s", tokens[0]);
    for (size_t index = 0; command[index] != '\0'; ++index) {
        command[index] = (char)toupper((unsigned char)command[index]);
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (!lex_arity(count, 1)) {
            return ST_SYNTAX;
        }
        *stop = true;
        return ST_OK;
    }
    if (strcmp(command, "CREATE") == 0) {
        if (!lex_arity(count, 4)) return ST_SYNTAX;
        if (!lex_valid_id(tokens[1])) return ST_BAD_ARG;
        int tempo, key;
        StatusCode status = lex_parse_int(tokens[2], 20, 300, &tempo);
        if (status != ST_OK) return status;
        status = lex_parse_int(tokens[3], 0, 11, &key);
        if (status != ST_OK) return status;
        char out[160];
        status = ops_create(&registry, tokens[1], tempo, key, out, sizeof(out));
        if (status == ST_OK) printf("%s\n", out);
        return status;
    }
    if (strcmp(command, "SET") == 0) {
        if (!lex_arity(count, 6)) return ST_SYNTAX;
        if (!lex_valid_id(tokens[1])) return ST_BAD_ARG;
        int slot, degree, beats;
        StatusCode status = lex_parse_int(tokens[2], 0, 31, &slot);
        if (status != ST_OK) return status;
        status = lex_parse_int(tokens[3], 0, 11, &degree);
        if (status != ST_OK) return status;
        if (!lex_valid_quality(tokens[4])) return ST_BAD_ARG;
        status = lex_parse_int(tokens[5], 1, 16, &beats);
        if (status != ST_OK) return status;
        char out[160];
        status = ops_set(&registry, &journal, tokens[1], slot, degree, tokens[4],
                         beats, out, sizeof(out));
        if (status == ST_OK) printf("%s\n", out);
        return status;
    }
    if (strcmp(command, "REMOVE") == 0) {
        if (!lex_arity(count, 3)) return ST_SYNTAX;
        if (!lex_valid_id(tokens[1])) return ST_BAD_ARG;
        int slot;
        StatusCode status = lex_parse_int(tokens[2], 0, 31, &slot);
        if (status != ST_OK) return status;
        char out[160];
        status = ops_remove(&registry, &journal, tokens[1], slot, out, sizeof(out));
        if (status == ST_OK) printf("%s\n", out);
        return status;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        if (!lex_arity(count, 3)) return ST_SYNTAX;
        if (!lex_valid_id(tokens[1])) return ST_BAD_ARG;
        int steps;
        StatusCode status = lex_parse_int(tokens[2], 1, 64, &steps);
        if (status != ST_OK) return status;
        char out[160];
        status = ops_rollback(&registry, &journal, tokens[1], steps, out, sizeof(out));
        if (status == ST_OK) printf("%s\n", out);
        return status;
    }
    if (strcmp(command, "FILTER") == 0) {
        if (!lex_arity(count, 4)) return ST_SYNTAX;
        if (!lex_valid_quality(tokens[1])) return ST_BAD_ARG;
        int low, high;
        StatusCode status = lex_parse_int(tokens[2], 0, 16, &low);
        if (status != ST_OK) return status;
        status = lex_parse_int(tokens[3], 0, 16, &high);
        if (status != ST_OK) return status;
        if (low > high) return ST_BAD_ARG;
        srch_filter(&registry, tokens[1], low, high);
        return ST_OK;
    }
    if (strcmp(command, "REPORT") == 0) {
        if (!lex_arity(count, 2)) return ST_SYNTAX;
        if (!lex_valid_id(tokens[1])) return ST_BAD_ARG;
        const Loop *loop = reg_find_const(&registry, tokens[1]);
        if (loop == NULL) return ST_NOT_FOUND;
        if (loop->chord_count == 0) return ST_EMPTY;
        char out[320];
        met_report(loop, out, sizeof(out));
        printf("%s\n", out);
        return ST_OK;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        if (!lex_arity(count, 2)) return ST_SYNTAX;
        int limit;
        StatusCode status = lex_parse_int(tokens[1], 1, 100, &limit);
        if (status != ST_OK) return status;
        srch_leaderboard(&registry, limit);
        return ST_OK;
    }
    return ST_SYNTAX;
}

int main(void) {
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = lex_tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        bool stop = false;
        StatusCode status = dispatch(tokens, count, &stop);
        if (status != ST_OK) {
            printf("%s\n", status_text(status));
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
