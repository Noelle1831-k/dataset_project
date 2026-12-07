#include "common.h"

static void uppercase(char *text) {
    while (*text != '\0') {
        *text = (char)toupper((unsigned char)*text);
        text++;
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    char line[MAX_LINE];
    char command[32];
    char rest[MAX_LINE];
    char message[160];
    char row_text[160];
    TokenList tokens;
    Selection selection;
    Receipt receipt;

    reg_init(&registry);
    if (jrn_init(&journal, MAX_HISTORY) != ST_OK) {
        return 0;
    }
    while (fgets(line, sizeof(line), stdin) != NULL) {
        StatusCode status = lex_split_command(line, command, sizeof(command),
                                              rest, sizeof(rest));
        int index;
        message[0] = '\0';
        if (status == ST_EMPTY) {
            continue;
        }
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
            continue;
        }
        uppercase(command);
        status = lex_tokenize(rest, &tokens);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0 ||
            strcmp(command, "EOF") == 0) {
            if (tokens.count != 0) {
                printf("ERR BAD_ARG\n");
                continue;
            }
            break;
        }
        if (strcmp(command, "REGISTER") == 0) {
            status = ops_register(&registry, &journal, &tokens, message, sizeof(message));
        } else if (strcmp(command, "UPDATE") == 0) {
            status = ops_update(&registry, &journal, &tokens, message, sizeof(message));
        } else if (strcmp(command, "REMOVE") == 0) {
            status = ops_remove(&registry, &journal, &tokens, message, sizeof(message));
        } else if (strcmp(command, "ROLLBACK") == 0) {
            status = ops_rollback(&registry, &journal, &tokens, message, sizeof(message));
        } else if (strcmp(command, "INSPECT") == 0) {
            status = ops_inspect(&registry, &tokens, &receipt);
            if (status == ST_OK) {
                dom_line(&receipt, message, sizeof(message));
            }
        } else if (strcmp(command, "FILTER") == 0) {
            status = srch_filter(&registry, &tokens, &selection);
            if (status == ST_OK) {
                if (selection.count == 0) {
                    printf("EMPTY\n");
                } else {
                    for (index = 0; index < selection.count; index++) {
                        dom_line(selection.items[index], row_text, sizeof(row_text));
                        printf("%s\n", row_text);
                    }
                }
            }
        } else if (strcmp(command, "REPORT") == 0) {
            if (tokens.count != 0) {
                status = ST_BAD_ARG;
            } else {
                met_report(&registry, stdout);
            }
        } else {
            status = ST_UNKNOWN;
        }
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
        } else if (message[0] != '\0') {
            printf("%s\n", message);
        }
    }
    jrn_free(&journal);
    return 0;
}
