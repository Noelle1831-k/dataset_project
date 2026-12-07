#include "app.h"

static const char *KNOWN[11] = {
    "INIT", "SPAWN", "STRIKE", "UPGRADE", "WAVE",
    "UNDO", "LIST", "TOP", "STATE", "STATS", "QUIT"
};

static bool is_known_verb(const char *verb) {
    for (int i = 0; i < 11; ++i) {
        if (strcmp(verb, KNOWN[i]) == 0) {
            return true;
        }
    }
    return false;
}

static bool is_mutation(const char *verb) {
    return strcmp(verb, "SPAWN") == 0 || strcmp(verb, "STRIKE") == 0 ||
           strcmp(verb, "UPGRADE") == 0 || strcmp(verb, "WAVE") == 0;
}

static void handle_init(Game *game, UndoLog *log, const Tokens *tokens) {
    if (tokens->count != 3) {
        printf("ERR ARG\n");
        return;
    }
    int waves = 0;
    int hp = 0;
    if (!parse_int(tokens->items[1], &waves) ||
        !parse_int(tokens->items[2], &hp)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(waves, 1, MAX_WAVES) || !in_range(hp, 1, 100000)) {
        printf("ERR RANGE\n");
        return;
    }
    game_init(game, waves, hp);
    history_clear(log);
    printf("OK INIT wave=1 max_waves=%d hp=%d atk=%d score=0 coins=%d\n",
           waves, hp, game->atk, game->coins);
}

static void handle_mutation(Game *game, UndoLog *log, const Tokens *tokens) {
    const char *verb = tokens->items[0];
    Snapshot saved;
    capture_state(game, &saved);
    const char *error = NULL;
    if (strcmp(verb, "SPAWN") == 0) {
        error = spawn_enemy(game, tokens);
    } else if (strcmp(verb, "STRIKE") == 0) {
        error = strike_enemy(game, tokens);
    } else if (strcmp(verb, "UPGRADE") == 0) {
        error = upgrade_weapon(game, tokens);
    } else {
        error = advance_wave(game, tokens);
    }
    if (error != NULL) {
        printf("ERR %s\n", error);
        return;
    }
    history_push(log, &saved, verb);
}

static void handle_undo(Game *game, UndoLog *log, const Tokens *tokens) {
    if (tokens->count != 1) {
        printf("ERR ARG\n");
        return;
    }
    Snapshot snap;
    char undone[VERB_LEN];
    if (!history_pop(log, &snap, undone)) {
        printf("ERR EMPTY\n");
        return;
    }
    restore_state(game, &snap);
    printf("OK UNDO cmd=%s wave=%d hp=%d score=%d coins=%d\n",
           undone, game->wave, game->hp, game->score, game->coins);
}

static void handle_command(Game *game, UndoLog *log, const Tokens *tokens) {
    const char *verb = tokens->items[0];
    if (!is_known_verb(verb)) {
        printf("ERR CMD\n");
        return;
    }
    if (!game->started && strcmp(verb, "INIT") != 0) {
        printf("ERR NOT_INIT\n");
        return;
    }
    if (strcmp(verb, "INIT") == 0) {
        handle_init(game, log, tokens);
        return;
    }
    if (is_mutation(verb)) {
        handle_mutation(game, log, tokens);
        return;
    }
    if (strcmp(verb, "UNDO") == 0) {
        handle_undo(game, log, tokens);
        return;
    }
    if (strcmp(verb, "LIST") == 0) {
        const char *error = list_enemies(game, tokens);
        if (error != NULL) {
            printf("ERR %s\n", error);
        }
        return;
    }
    if (strcmp(verb, "TOP") == 0) {
        const char *error = top_enemies(game, tokens);
        if (error != NULL) {
            printf("ERR %s\n", error);
        }
        return;
    }
    if (strcmp(verb, "STATE") == 0) {
        if (tokens->count != 1) {
            printf("ERR ARG\n");
            return;
        }
        print_state(game, history_depth(log));
        return;
    }
    if (strcmp(verb, "STATS") == 0) {
        if (tokens->count != 1) {
            printf("ERR ARG\n");
            return;
        }
        print_stats(game, history_depth(log));
    }
}

int main(void) {
    static char line[1024];
    Game game;
    UndoLog log;
    game_clear(&game);
    memset(&log, 0, sizeof(log));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        tokenize_line(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (strcmp(tokens.items[0], "QUIT") == 0) {
            if (tokens.count > 1) {
                printf("ERR ARG\n");
                continue;
            }
            printf("OK QUIT\n");
            break;
        }
        handle_command(&game, &log, &tokens);
    }
    history_free(&log);
    return 0;
}
