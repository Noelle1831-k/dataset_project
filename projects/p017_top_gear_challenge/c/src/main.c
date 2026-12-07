#include "app.h"

static int is_known(const char *command) {
    const char *names[] = {"ADD", "TUNE", "RETIRE", "DRIVE", "UNDO", "STATUS", "RANK", "STATS"};
    for (int index = 0; index < 8; index += 1) {
        if (strcmp(command, names[index]) == 0) {
            return 1;
        }
    }
    return 0;
}

int main(void) {
    static State state;
    memset(&state, 0, sizeof(State));
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        int parsed = parse_line(line, &tokens);
        if (parsed < 0) {
            printf("ERR BAD_ARGS\n");
            continue;
        }
        if (parsed == 0) {
            continue;
        }
        const char *command = tokens.item[0];
        if (strcmp(command, "QUIT") == 0) {
            if (tokens.count != 1) {
                printf("ERR BAD_ARGS\n");
                continue;
            }
            break;
        }
        if (strcmp(command, "INIT") == 0) {
            mut_init(&state, &tokens);
        } else if (!is_known(command)) {
            printf("ERR UNKNOWN\n");
        } else if (!state.initialized) {
            printf("ERR NO_INIT\n");
        } else if (strcmp(command, "ADD") == 0) {
            mut_add(&state, &tokens);
        } else if (strcmp(command, "TUNE") == 0) {
            mut_tune(&state, &tokens);
        } else if (strcmp(command, "RETIRE") == 0) {
            mut_retire(&state, &tokens);
        } else if (strcmp(command, "DRIVE") == 0) {
            mut_drive(&state, &tokens);
        } else if (strcmp(command, "STATUS") == 0) {
            query_status(&state, &tokens);
        } else if (strcmp(command, "RANK") == 0) {
            ranking_print(&state, &tokens);
        } else if (strcmp(command, "STATS") == 0) {
            analytics_print(&state, &tokens);
        } else if (tokens.count != 1) {
            printf("ERR BAD_ARGS\n");
        } else {
            char label[16];
            if (history_undo(&state, label)) {
                printf("OK UNDO %s\n", label);
            } else {
                printf("ERR EMPTY_HISTORY\n");
            }
        }
    }
    return 0;
}
