#include "app.h"

static Store store_state;
static History history_state;

int main(void) {
    char line[1024];
    Tokens tokens;
    char command[TOKEN_LEN];
    memset(&store_state, 0, sizeof(store_state));
    memset(&history_state, 0, sizeof(history_state));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        tokenize_line(line, &tokens);
        command_of(&tokens, command, sizeof(command));
        if (command[0] == '\0') {
            continue;
        }
        if (strcmp(command, "QUIT") == 0) {
            if (tokens.count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        if (strcmp(command, "CREATE") == 0) {
            do_create(&store_state, &tokens);
        } else if (strcmp(command, "ADD") == 0) {
            do_add(&store_state, &tokens, &history_state);
        } else if (strcmp(command, "UPDATE") == 0) {
            do_update(&store_state, &tokens, &history_state);
        } else if (strcmp(command, "DEL") == 0) {
            do_delete(&store_state, &tokens, &history_state);
        } else if (strcmp(command, "UNDO") == 0) {
            do_undo(&store_state, &tokens, &history_state);
        } else if (strcmp(command, "LIST") == 0) {
            do_list(&store_state, &tokens);
        } else if (strcmp(command, "RANK") == 0) {
            do_rank(&store_state, &tokens);
        } else if (strcmp(command, "SUMMARY") == 0) {
            do_summary(&store_state, &tokens);
        } else if (strcmp(command, "GROUPS") == 0) {
            do_groups(&store_state, &tokens);
        } else {
            printf("ERR SYNTAX\n");
        }
    }
    return 0;
}
