#include "app.h"

void handle(Game *game, char *tokens[], int count) {
    to_upper(tokens[0]);
    char **args = count > 1 ? &tokens[1] : NULL;
    int argc = count - 1;
    if (strcmp(tokens[0], "INIT") == 0) {
        cmd_init(game, args, argc);
    } else if (strcmp(tokens[0], "CLAIM") == 0) {
        cmd_claim(game, args, argc);
    } else if (strcmp(tokens[0], "MOVE") == 0) {
        cmd_move(game, args, argc);
    } else if (strcmp(tokens[0], "TICK") == 0) {
        cmd_tick(game, args, argc);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        cmd_undo(game, args, argc);
    } else if (strcmp(tokens[0], "QUERY") == 0) {
        cmd_query(game, args, argc);
    } else if (strcmp(tokens[0], "RANK") == 0) {
        cmd_rank(game, args, argc);
    } else if (strcmp(tokens[0], "STATS") == 0) {
        cmd_stats(game, args, argc);
    } else {
        printf("ERR SYNTAX\n");
    }
}

void run(void) {
    static Game game;
    game_ctor(&game);
    char buffer[8192];
    char *tokens[32];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        int count = tokenize(buffer, tokens, 32);
        if (count == 0) {
            continue;
        }
        to_upper(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        handle(&game, tokens, count);
    }
}

int main(void) {
    run();
    return 0;
}
