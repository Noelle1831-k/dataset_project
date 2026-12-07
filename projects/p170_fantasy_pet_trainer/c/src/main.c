#include "app.h"

static bool handle_undo(Game *game, char args[][MAX_TOKEN], int nargs) {
    if (nargs > 1) {
        printf("ERR SYNTAX\n");
        return true;
    }
    int steps = 1;
    if (nargs == 1 && !parse_integer(args[0], 1, 100, &steps)) {
        printf("ERR ARG\n");
        return true;
    }
    if (history_can_undo(game, steps)) {
        history_undo(game, steps);
        printf("OK UNDO %d\n", steps);
    } else {
        printf("ERR NO_HISTORY\n");
    }
    return true;
}

static bool dispatch(Game *game, char tokens[][MAX_TOKEN], int count) {
    if (count == 0) {
        return true;
    }
    char command[32];
    command_upper(tokens[0], command, sizeof(command));
    char (*args)[MAX_TOKEN] = tokens + 1;
    int nargs = count - 1;
    char out[MAX_LINE];
    if (strcmp(command, "ADD") == 0) {
        add_pet(game, args, nargs, out, sizeof(out));
        printf("%s\n", out);
    } else if (strcmp(command, "TRAIN") == 0) {
        train_pet(game, args, nargs, out, sizeof(out));
        printf("%s\n", out);
    } else if (strcmp(command, "CONTEST") == 0) {
        run_contest(game, args, nargs, out, sizeof(out));
        printf("%s\n", out);
    } else if (strcmp(command, "TOURNAMENT") == 0) {
        run_tournament(game, args, nargs, out, sizeof(out));
        printf("%s\n", out);
    } else if (strcmp(command, "QUERY") == 0) {
        char lines[101][MAX_LINE];
        int written = run_query(game, args, nargs, lines, 101);
        for (int i = 0; i < written; i += 1) {
            printf("%s\n", lines[i]);
        }
    } else if (strcmp(command, "STATS") == 0) {
        char lines[2][MAX_LINE];
        int written = run_stats(game, args, nargs, lines, 2);
        for (int i = 0; i < written; i += 1) {
            printf("%s\n", lines[i]);
        }
    } else if (strcmp(command, "UNDO") == 0) {
        return handle_undo(game, args, nargs);
    } else if (strcmp(command, "QUIT") == 0) {
        return false;
    } else {
        printf("ERR SYNTAX\n");
    }
    return true;
}

int main(void) {
    Game *game = (Game *)calloc(1, sizeof(Game));
    if (game == NULL) {
        return 1;
    }
    game_init(game);
    char line[512];
    bool running = true;
    while (running && fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][MAX_TOKEN];
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        running = dispatch(game, tokens, count);
    }
    free(game);
    return 0;
}
