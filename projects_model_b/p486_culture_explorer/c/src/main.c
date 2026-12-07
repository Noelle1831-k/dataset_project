#include "common.h"

static void print_status(StatusCode status) {
    printf("ERR %s\n", lex_status_text(status));
}

static void dispatch(char **tokens, int count, Registry *registry, Journal *journal) {
    char *command = tokens[0];
    char **args = &tokens[1];
    int argc = count - 1;
    lex_canonical(command);
    if (lex_is_stop(command)) {
        return;
    }
    if (strcmp(command, "REGISTER") == 0) {
        StatusCode status = ops_register(registry, journal, args, argc);
        if (status == ST_OK) {
            printf("OK REGISTER %s\n", args[0]);
        } else {
            print_status(status);
        }
    } else if (strcmp(command, "UPDATE") == 0) {
        StatusCode status = ops_update(registry, journal, args, argc);
        if (status == ST_OK) {
            printf("OK UPDATE %s\n", args[0]);
        } else {
            print_status(status);
        }
    } else if (strcmp(command, "REMOVE") == 0) {
        StatusCode status = ops_remove(registry, journal, args, argc);
        if (status == ST_OK) {
            printf("OK REMOVE %s\n", args[0]);
        } else {
            print_status(status);
        }
    } else if (strcmp(command, "ROLLBACK") == 0) {
        StatusCode status = ops_rollback(registry, journal, args, argc);
        if (status == ST_OK) {
            int64_t amount = 0;
            lex_parse_i64(args[0], 1, 1000, &amount);
            printf("OK ROLLBACK %" PRId64 "\n", amount);
        } else {
            print_status(status);
        }
    } else if (strcmp(command, "FILTER") == 0) {
        srch_filter(registry, args, argc);
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        srch_leaderboard(registry, args, argc);
    } else if (strcmp(command, "REPORT") == 0) {
        if (argc == 0) {
            met_report(registry);
        } else {
            printf("ERR SYNTAX\n");
        }
    } else if (strcmp(command, "INSPECT") == 0) {
        met_inspect(registry, args, argc);
    } else {
        printf("ERR SYNTAX\n");
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[4096];
    char *tokens[MAX_TOKENS];
    bool stop = false;
    while (!stop && fgets(line, (int)sizeof(line), stdin) != NULL) {
        int count = lex_tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        lex_canonical(tokens[0]);
        stop = lex_is_stop(tokens[0]);
        dispatch(tokens, count, &registry, &journal);
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
