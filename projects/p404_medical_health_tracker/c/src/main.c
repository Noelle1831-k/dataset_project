#include "app.h"

int main(void) {
    static State state;
    char line[4096];
    char *tokens[MAX_TOKENS];
    int count = 0;
    int argc = 0;
    char **args = NULL;
    state_init(&state);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        argc = count - 1;
        args = (argc > 0) ? &tokens[1] : tokens;
        if (strcmp(tokens[0], "ADD") == 0) {
            cmd_add(&state, args, argc);
        } else if (strcmp(tokens[0], "UPDATE") == 0) {
            cmd_update(&state, args, argc);
        } else if (strcmp(tokens[0], "DEL") == 0) {
            cmd_del(&state, args, argc);
        } else if (strcmp(tokens[0], "UNDO") == 0) {
            cmd_undo(&state, args, argc);
        } else if (strcmp(tokens[0], "LIST") == 0) {
            cmd_list(&state, args, argc);
        } else if (strcmp(tokens[0], "RANK") == 0) {
            cmd_rank(&state, args, argc);
        } else if (strcmp(tokens[0], "STATS") == 0) {
            cmd_stats(&state, args, argc);
        } else {
            printf("ERR CMD\n");
        }
    }
    return 0;
}
