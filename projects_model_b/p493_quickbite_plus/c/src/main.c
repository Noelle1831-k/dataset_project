#include "common.h"

static int known_command(const char *command) {
    return strcmp(command, "REGISTER") == 0 || strcmp(command, "UPDATE") == 0 ||
           strcmp(command, "REMOVE") == 0 || strcmp(command, "FILTER") == 0 ||
           strcmp(command, "PLAN") == 0 || strcmp(command, "ROLLBACK") == 0 ||
           strcmp(command, "REPORT") == 0;
}

int main(void) {
    Registry reg;
    Journal journal;
    memset(&reg, 0, sizeof(reg));
    memset(&journal, 0, sizeof(journal));
    char raw[600];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        raw[strcspn(raw, "\r\n")] = '\0';
        if (lex_blank(raw)) continue;
        Pair pairs[16];
        char command[32];
        int pair_count = 0;
        if (!lex_parse_line(raw, command, sizeof(command), pairs, &pair_count)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (pair_count != 0) {
                printf("ERR BAD_ARG\n");
                continue;
            }
            break;
        }
        reg_note_command(&reg);
        if (!known_command(command)) {
            printf("ERR UNKNOWN_CMD\n");
            continue;
        }
        Output out;
        out.count = 0;
        StatusCode status = ops_dispatch(&reg, &journal, command, pairs, pair_count, &out);
        if (status != ST_OK) {
            printf("ERR %s\n", status_name(status));
            continue;
        }
        for (int index = 0; index < out.count; ++index) {
            printf("%s\n", out.lines[index]);
        }
    }
    jrn_free(&journal);
    reg_free(&reg);
    return 0;
}
