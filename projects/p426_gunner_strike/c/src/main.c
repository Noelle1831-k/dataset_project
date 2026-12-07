#include "app.h"

static void dispatch(Game *game, char **tokens, int count, char *out, int cap)
{
    int argc = count - 1;
    char **args = tokens + 1;
    if (strcmp(tokens[0], "INIT") == 0) {
        cmd_init(game, args, argc, out, cap);
    } else if (strcmp(tokens[0], "SPAWN") == 0) {
        cmd_spawn(game, args, argc, out, cap);
    } else if (strcmp(tokens[0], "FIRE") == 0) {
        cmd_fire(game, args, argc, out, cap);
    } else if (strcmp(tokens[0], "MOVE") == 0) {
        cmd_move(game, args, argc, out, cap);
    } else if (strcmp(tokens[0], "UPGRADE") == 0) {
        cmd_upgrade(game, args, argc, out, cap);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        cmd_undo(game, argc, out, cap);
    } else if (strcmp(tokens[0], "STATE") == 0) {
        if (argc != 0) {
            snprintf(out, cap, "ERR ARG");
        } else {
            cmd_state(game, out, cap);
        }
    } else if (strcmp(tokens[0], "RANK") == 0) {
        cmd_rank(game, args, argc, out, cap);
    } else if (strcmp(tokens[0], "STATS") == 0) {
        if (argc != 0) {
            snprintf(out, cap, "ERR ARG");
        } else {
            cmd_stats(game, out, cap);
        }
    } else {
        snprintf(out, cap, "ERR CMD");
    }
}

int main(void)
{
    Game game;
    char line[4096];
    char work[4096];
    char out[OUT_CAP];
    char *tokens[MAX_TOKENS];
    int count = 0;
    state_new(&game);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        snprintf(work, sizeof(work), "%s", line);
        count = tokenize_line(work, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        out[0] = '\0';
        dispatch(&game, tokens, count, out, OUT_CAP);
        printf("%s\n", out);
    }
    return 0;
}
