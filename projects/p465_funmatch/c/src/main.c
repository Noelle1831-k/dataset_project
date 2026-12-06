#include "app.h"

static GameStore store;
static char line_buffer[4096];
static char *tokens[MAX_TOKENS];

int main(void) {
    while (fgets(line_buffer, sizeof(line_buffer), stdin) != NULL) {
        int count = tokenize_line(line_buffer, tokens, MAX_TOKENS);
        int argc = 0;
        char **argv = NULL;
        if (count == 0) {
            continue;
        }
        upper_text(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        argc = count - 1;
        argv = tokens + 1;
        if (strcmp(tokens[0], "CREATE") == 0) {
            cmd_create(&store, argc, argv);
        } else if (strcmp(tokens[0], "FLIP") == 0) {
            cmd_flip(&store, argc, argv);
        } else if (strcmp(tokens[0], "UNDO") == 0) {
            cmd_undo(&store, argc, argv);
        } else if (strcmp(tokens[0], "STATS") == 0) {
            cmd_stats(&store, argc, argv);
        } else if (strcmp(tokens[0], "LIST") == 0) {
            cmd_list(&store, argc, argv);
        } else if (strcmp(tokens[0], "RANK") == 0) {
            cmd_rank(&store, argc, argv);
        } else if (strcmp(tokens[0], "REMOVE") == 0) {
            cmd_remove(&store, argc, argv);
        } else {
            print_err("UNKNOWN");
        }
    }
    return 0;
}
