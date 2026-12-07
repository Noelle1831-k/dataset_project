#include "app.h"

static const char *const COMMANDS[] = {"INIT", "RECRUIT", "DEVELOP", "ATTACK", "MOVE",
                                       "UNDO", "STEP", "STATE", "QUERY", "RANK",
                                       "STATS", "SCORE", "QUIT"};
static const int COMMAND_COUNT = 13;

static bool is_command(const char *name) {
    for (int index = 0; index < COMMAND_COUNT; index += 1) {
        if (strcmp(name, COMMANDS[index]) == 0) {
            return true;
        }
    }
    return false;
}

static int arg_count(const char *name) {
    if (strcmp(name, "RECRUIT") == 0) {
        return 2;
    }
    if (strcmp(name, "ATTACK") == 0 || strcmp(name, "MOVE") == 0) {
        return 3;
    }
    return 1;
}

static bool build_init(const Tokens *tokens, Game *game, char *line) {
    int values[2];
    const char *code = NULL;
    if (!arg_numbers(tokens, 2, values, &code)) {
        error_line(code, line);
        return false;
    }
    if (values[0] < 1 || values[0] > 64) {
        error_line("BAD_TERRITORY", line);
        return false;
    }
    if (values[1] < 0 || values[1] > 1000000) {
        error_line("BAD_GOLD", line);
        return false;
    }
    init_game(game, values[0], values[1]);
    clear_history(game);
    sprintf(line, "OK INIT %d %d", values[0], values[1]);
    return true;
}

static void dispatch(Game *game, const Tokens *tokens, char *out) {
    const char *name = tokens->words[0];
    if (!is_command(name)) {
        error_line("BAD_COMMAND", out);
        return;
    }
    if (strcmp(name, "STEP") == 0 || strcmp(name, "UNDO") == 0 ||
        strcmp(name, "STATS") == 0 || strcmp(name, "SCORE") == 0) {
        if (tokens->count != 1) {
            error_line("BAD_ARGC", out);
            return;
        }
        if (strcmp(name, "STEP") == 0) {
            step(game, out);
        } else if (strcmp(name, "UNDO") == 0) {
            char undone[TOKEN_LEN];
            if (!undo(game, undone)) {
                error_line("NOTHING_TO_UNDO", out);
            } else {
                sprintf(out, "OK UNDO %s", undone);
            }
        } else if (strcmp(name, "STATS") == 0) {
            stats_text(game, out);
        } else {
            score_line(game, out);
        }
        return;
    }
    int values[3];
    const char *code = NULL;
    if (!arg_numbers(tokens, arg_count(name), values, &code)) {
        error_line(code, out);
        return;
    }
    if (strcmp(name, "RECRUIT") == 0) {
        recruit(game, values[0], values[1], out);
    } else if (strcmp(name, "DEVELOP") == 0) {
        develop(game, values[0], out);
    } else if (strcmp(name, "MOVE") == 0) {
        move_army(game, values[0], values[1], values[2], out);
    } else if (strcmp(name, "ATTACK") == 0) {
        attack(game, values[0], values[1], values[2], out);
    } else if (strcmp(name, "STATE") == 0) {
        state_text(game, values[0], out);
    } else if (strcmp(name, "QUERY") == 0) {
        owner_lines(game, values[0], out);
    } else {
        rank_lines(game, values[0], out);
    }
}

int main(void) {
    Game game;
    memset(&game, 0, sizeof(Game));
    bool ready = false;
    char raw[256];
    char out[OUT_SIZE];
    Tokens tokens;
    while (fgets(raw, (int)sizeof(raw), stdin) != NULL) {
        tokenize(raw, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        const char *name = tokens.words[0];
        if (strcmp(name, "QUIT") == 0) {
            break;
        }
        if (!ready && strcmp(name, "INIT") != 0) {
            printf("ERR NO_INIT\n");
            continue;
        }
        if (strcmp(name, "INIT") == 0) {
            Game fresh;
            char line[OUT_SIZE];
            memset(&fresh, 0, sizeof(Game));
            if (build_init(&tokens, &fresh, line)) {
                game = fresh;
                ready = true;
            }
            printf("%s\n", line);
            continue;
        }
        dispatch(&game, &tokens, out);
        printf("%s\n", out);
    }
    return 0;
}
