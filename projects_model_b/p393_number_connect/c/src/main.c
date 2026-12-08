#include "common.h"

static int handle(OperationEngine *eng, char **tokens, int count) {
    char word[16];
    ArgKind kinds[4];
    int64_t args[4];
    lex_command(tokens[0], word, sizeof(word));
    if (strcmp(word, "EXIT") == 0 || strcmp(word, "QUIT") == 0) {
        return 1;
    }
    if (strcmp(word, "INIT") == 0) {
        if (!lex_arity(count, 2)) {
            puts(ERR_SYNTAX);
            return 0;
        }
        kinds[0] = ARG_CAP;
        if (!lex_decode(tokens, count, kinds, 1, args)) {
            puts(ERR_RANGE);
            return 0;
        }
        ops_init(eng, args[0]);
        return 0;
    }
    if (strcmp(word, "ADD") == 0) {
        if (!lex_arity(count, 5)) {
            puts(ERR_SYNTAX);
            return 0;
        }
        kinds[0] = ARG_ID;
        kinds[1] = ARG_NUM;
        kinds[2] = ARG_POS;
        kinds[3] = ARG_POS;
        if (!lex_decode(tokens, count, kinds, 4, args)) {
            puts(ERR_RANGE);
            return 0;
        }
        ops_add(eng, args[0], args[1], args[2], args[3]);
        return 0;
    }
    if (strcmp(word, "LINK") == 0) {
        if (!lex_arity(count, 3)) {
            puts(ERR_SYNTAX);
            return 0;
        }
        kinds[0] = ARG_ID;
        kinds[1] = ARG_ID;
        if (!lex_decode(tokens, count, kinds, 2, args)) {
            puts(ERR_RANGE);
            return 0;
        }
        ops_link(eng, args[0], args[1]);
        return 0;
    }
    if (strcmp(word, "UNDO") == 0) {
        if (!lex_arity(count, 2)) {
            puts(ERR_SYNTAX);
            return 0;
        }
        kinds[0] = ARG_UNDO;
        if (!lex_decode(tokens, count, kinds, 1, args)) {
            puts(ERR_RANGE);
            return 0;
        }
        ops_undo(eng, args[0]);
        return 0;
    }
    if (strcmp(word, "FILTER") == 0) {
        Path *rows[NC_MAX_PATHS];
        int64_t shown;
        if (!lex_arity(count, 4)) {
            puts(ERR_SYNTAX);
            return 0;
        }
        kinds[0] = ARG_NUM;
        kinds[1] = ARG_NUM;
        kinds[2] = ARG_MINLEN;
        if (!lex_decode(tokens, count, kinds, 3, args) || args[0] > args[1]) {
            puts(ERR_RANGE);
            return 0;
        }
        shown = srch_select(&eng->reg, args[0], args[1], args[2], rows, NC_MAX_PATHS);
        printf("OK FILTER %" PRId64 "\n", shown);
        met_print_rows(rows, shown);
        return 0;
    }
    if (strcmp(word, "RANK") == 0) {
        Path *rows[NC_MAX_PATHS];
        int64_t shown;
        if (!lex_arity(count, 2)) {
            puts(ERR_SYNTAX);
            return 0;
        }
        kinds[0] = ARG_K;
        if (!lex_decode(tokens, count, kinds, 1, args)) {
            puts(ERR_RANGE);
            return 0;
        }
        if (eng->reg.path_count == 0) {
            puts(ERR_EMPTY);
            return 0;
        }
        shown = srch_top(&eng->reg, args[0], rows, NC_MAX_PATHS);
        printf("OK RANK %" PRId64 "\n", shown);
        met_print_rows(rows, shown);
        return 0;
    }
    if (strcmp(word, "STATS") == 0) {
        if (!lex_arity(count, 1)) {
            puts(ERR_SYNTAX);
            return 0;
        }
        met_print_stats(&eng->reg);
        return 0;
    }
    if (strcmp(word, "INSPECT") == 0) {
        if (!lex_arity(count, 2)) {
            puts(ERR_SYNTAX);
            return 0;
        }
        kinds[0] = ARG_ID;
        if (!lex_decode(tokens, count, kinds, 1, args)) {
            puts(ERR_RANGE);
            return 0;
        }
        ops_inspect(eng, args[0]);
        return 0;
    }
    puts(ERR_SYNTAX);
    return 0;
}

int main(void) {
    OperationEngine *eng = (OperationEngine *)malloc(sizeof(OperationEngine));
    char line[1024];
    if (eng == NULL) {
        return 0;
    }
    reg_init(&eng->reg, 0);
    eng->journal.count = 0;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[NC_MAX_TOKENS];
        int count = lex_split(line, tokens, NC_MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (handle(eng, tokens, count)) {
            break;
        }
    }
    jrn_clear(&eng->journal);
    reg_release(&eng->reg);
    free(eng);
    return 0;
}
