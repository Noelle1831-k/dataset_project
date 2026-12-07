#include "common.h"

static void print_result(StatusCode status, const char *output) {
    if (status == ST_OK) {
        printf("%s\n", output);
    } else {
        printf("ERR %s\n", ops_status_name(status));
    }
}

int main(void) {
    Registry registry;
    JournalLog journal;
    OperationEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    char line[512];
    char tokens[MAX_TOKENS][TOKEN_LEN];
    char output[16384];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = lex_tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) continue;
        char command[16];
        lex_upper(tokens[0], command, sizeof(command));
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        if (strcmp(command, "NEW") == 0) {
            print_result(ops_create(&engine, tokens, count, output, sizeof(output)), output);
        } else if (strcmp(command, "EDIT") == 0) {
            print_result(ops_edit(&engine, tokens, count, output, sizeof(output)), output);
        } else if (strcmp(command, "REMOVE") == 0) {
            print_result(ops_remove(&engine, tokens, count, output, sizeof(output)), output);
        } else if (strcmp(command, "UNDO") == 0) {
            print_result(ops_undo(&engine, tokens, count, output, sizeof(output)), output);
        } else if (strcmp(command, "INSPECT") == 0) {
            if (count != 2) {
                printf("ERR SYNTAX\n");
                continue;
            }
            char argument[16];
            lex_upper(tokens[1], argument, sizeof(argument));
            if (strcmp(argument, "STATS") == 0) {
                met_stats(&registry, output, sizeof(output));
                printf("%s\n", output);
                continue;
            }
            if (!lex_id(tokens[1])) {
                printf("ERR ID\n");
                continue;
            }
            const Image *image = reg_get_const(&registry, tokens[1]);
            if (image == NULL) {
                printf("ERR NOT_FOUND\n");
                continue;
            }
            met_inspect(image, output, sizeof(output));
            printf("%s\n", output);
        } else if (strcmp(command, "FIND") == 0) {
            print_result(srch_find(&registry, tokens + 1, count - 1, output, sizeof(output)),
                         output);
        } else if (strcmp(command, "RANK") == 0) {
            print_result(srch_rank(&registry, tokens + 1, count - 1, output, sizeof(output)),
                         output);
        } else {
            printf("ERR SYNTAX\n");
        }
    }
    return 0;
}
