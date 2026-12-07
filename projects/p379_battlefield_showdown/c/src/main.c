#include "app.h"

static void dispatch(const Tokens *tokens, Arena *arena, History *history) {
    char command[MAX_TOKEN];
    to_upper(command, tokens->text[0]);
    if (strcmp(command, "INIT") == 0) {
        cmd_init(arena, history, tokens);
    } else if (strcmp(command, "ADD") == 0) {
        cmd_add(arena, history, tokens);
    } else if (strcmp(command, "ACT") == 0) {
        cmd_act(arena, history, tokens);
    } else if (strcmp(command, "STEP") == 0) {
        cmd_step(arena, history, tokens);
    } else if (strcmp(command, "UNDO") == 0) {
        cmd_undo(arena, history, tokens);
    } else if (strcmp(command, "LIST") == 0) {
        cmd_list(arena, tokens);
    } else if (strcmp(command, "RANK") == 0) {
        cmd_rank(arena, tokens);
    } else if (strcmp(command, "STATS") == 0) {
        cmd_stats(arena, tokens);
    } else if (strcmp(command, "STATE") == 0) {
        cmd_state(arena, tokens);
    } else {
        printf("ERR SYNTAX\n");
    }
}

int main(void) {
    Arena arena;
    memset(&arena, 0, sizeof(Arena));
    arena.initialized = false;
    History history;
    history_init(&history);
    char line[MAX_LINE];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        Tokens tokens;
        if (!parse_line(line, &tokens)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        char command[MAX_TOKEN];
        to_upper(command, tokens.text[0]);
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        dispatch(&tokens, &arena, &history);
    }
    free(history.slots);
    return 0;
}
