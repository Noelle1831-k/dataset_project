#include "app.h"

int main(void) {
    State *state = create_state();
    if (state == NULL) {
        return 0;
    }
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        char tokens[MAX_TOKENS][TOKEN_MAX];
        int count = 0;
        if (!tokenize_line(line, tokens, &count)) {
            continue;
        }
        const char *command = tokens[0];
        if (strcmp(command, "ADD") == 0) {
            command_add(state, tokens, count);
        } else if (strcmp(command, "UPDATE") == 0) {
            command_update(state, tokens, count);
        } else if (strcmp(command, "DELETE") == 0) {
            command_delete(state, tokens, count);
        } else if (strcmp(command, "COMPLETE") == 0) {
            command_complete(state, tokens, count);
        } else if (strcmp(command, "PLAN") == 0) {
            command_plan(state, tokens, count);
        } else if (strcmp(command, "RANK") == 0) {
            command_rank(state, tokens, count);
        } else if (strcmp(command, "STATS") == 0) {
            command_stats(state, tokens, count);
        } else if (strcmp(command, "UNDO") == 0) {
            if (count != 1) {
                printf("ERR ARG\n");
            } else {
                char original[16];
                if (undo_history(state, original, sizeof(original))) {
                    printf("OK UNDO %s\n", original);
                } else {
                    printf("ERR EMPTY\n");
                }
            }
        } else if (strcmp(command, "QUIT") == 0) {
            if (count != 1) {
                printf("ERR ARG\n");
            } else {
                break;
            }
        } else {
            printf("ERR UNKNOWN_CMD\n");
        }
    }
    destroy_state(state);
    return 0;
}
