#include "common.h"

int main(void) {
    Registry registry;
    reg_init(&registry);
    Journal *journal = (Journal *)calloc(1, sizeof(Journal));
    if (journal == NULL) return 1;
    jrn_init(journal, &registry);
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int ntok = lex_split(line, tokens, MAX_TOKENS);
        if (ntok == 0) continue;
        char command[16];
        size_t length = strlen(tokens[0]);
        if (length >= sizeof(command)) length = sizeof(command) - 1;
        for (size_t i = 0; i < length; ++i) {
            command[i] = (char)toupper((unsigned char)tokens[0][i]);
        }
        command[length] = '\0';
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) break;
        int ok = 0;
        if (strcmp(command, "REGISTER") == 0) ok = ops_register(&registry, tokens + 1, ntok - 1);
        else if (strcmp(command, "PLACE") == 0) ok = ops_place(&registry, tokens + 1, ntok - 1);
        else if (strcmp(command, "UPDATE") == 0) ok = ops_update(&registry, tokens + 1, ntok - 1);
        else if (strcmp(command, "REMOVE") == 0) ok = ops_remove(&registry, tokens + 1, ntok - 1);
        else if (strcmp(command, "FILTER") == 0) ok = srch_run_filter(&registry, tokens + 1, ntok - 1);
        else if (strcmp(command, "REPORT") == 0 && ntok == 1) {
            met_report(&registry);
            ok = 1;
        } else if (strcmp(command, "ROLLBACK") == 0) {
            int64_t steps = 0, remaining = 0;
            if (ntok == 2 && lex_parse_int(tokens[1], 1, 100000, &steps)
                && jrn_rollback(journal, &registry, steps, &remaining) == ST_OK) {
                printf("OK ROLLBACK steps=%" PRId64 " remaining=%" PRId64 "\n", steps, remaining);
                ok = 1;
            } else {
                printf("ERR ROLLBACK_RANGE\n");
            }
        } else {
            printf("ERR UNKNOWN_COMMAND\n");
        }
        if (ok && strcmp(command, "REGISTER") != 0 && strcmp(command, "PLACE") != 0
            && strcmp(command, "UPDATE") != 0 && strcmp(command, "REMOVE") != 0) {
            ok = 0;
        }
        if (ok) jrn_commit(journal, &registry);
    }
    free(journal);
    return 0;
}
