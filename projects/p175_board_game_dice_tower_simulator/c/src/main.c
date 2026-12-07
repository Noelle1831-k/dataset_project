#include "app.h"

typedef struct {
    bool ready;
    Game game;
    History hist;
} Engine;

static void handle_init(Engine *engine, char **args, int argc, char *out) {
    long long seed = 0;
    if (argc != 1) {
        snprintf(out, OUT_CAP, "%s", ERR_ARGS);
        return;
    }
    if (!app_require_range(args[0], 1, 2147483647, &seed)) {
        snprintf(out, OUT_CAP, "%s", ERR_NUM);
        return;
    }
    if (!game_init(&engine->game, seed)) {
        snprintf(out, OUT_CAP, "%s", ERR_NUM);
        return;
    }
    hist_clear(&engine->hist);
    engine->ready = true;
    snprintf(out, OUT_CAP, "OK INIT %lld", seed);
}

static void dispatch(Engine *engine, const char *cmd, char **args, int argc, char *out) {
    if (strcmp(cmd, "INIT") == 0) {
        handle_init(engine, args, argc, out);
        return;
    }
    if (!engine->ready) {
        snprintf(out, OUT_CAP, "%s", ERR_NO_INIT);
        return;
    }
    if (strcmp(cmd, "TIER") == 0) {
        cmd_tier(&engine->game, &engine->hist, args, argc, out);
    } else if (strcmp(cmd, "ADD") == 0) {
        cmd_add(&engine->game, &engine->hist, args, argc, out);
    } else if (strcmp(cmd, "ROLL") == 0) {
        cmd_roll(&engine->game, &engine->hist, args, argc, out);
    } else if (strcmp(cmd, "STEP") == 0) {
        cmd_step(&engine->game, &engine->hist, args, argc, out);
    } else if (strcmp(cmd, "UNDO") == 0) {
        if (argc != 0) {
            snprintf(out, OUT_CAP, "%s", ERR_ARGS);
        } else {
            cmd_undo(&engine->hist, &engine->game, out);
        }
    } else if (strcmp(cmd, "QUERY") == 0) {
        cmd_query(&engine->game, args, argc, out);
    } else if (strcmp(cmd, "RANK") == 0) {
        cmd_rank(&engine->game, args, argc, out);
    } else if (strcmp(cmd, "STATS") == 0) {
        if (argc != 0) {
            snprintf(out, OUT_CAP, "%s", ERR_ARGS);
        } else {
            cmd_stats(&engine->game, out);
        }
    } else if (strcmp(cmd, "STATE") == 0) {
        if (argc != 0) {
            snprintf(out, OUT_CAP, "%s", ERR_ARGS);
        } else {
            cmd_state(&engine->game, &engine->hist, out);
        }
    } else {
        snprintf(out, OUT_CAP, "%s", ERR_UNKNOWN);
    }
}

static Engine *engine_new(void) {
    Engine *engine = (Engine *)malloc(sizeof(Engine));
    if (engine == NULL) {
        return NULL;
    }
    engine->ready = false;
    engine->game.rolls = NULL;
    engine->game.roll_count = 0;
    engine->game.roll_cap = 0;
    engine->game.seed = 1;
    engine->game.tier_count = 0;
    engine->game.player_count = 0;
    hist_clear(&engine->hist);
    return engine;
}

int main(void) {
    size_t cap = 1024 * 1024;
    size_t len = 0;
    char *text = (char *)malloc(cap);
    Engine *engine = NULL;
    char out[OUT_CAP];
    size_t pos = 0;
    if (text == NULL) {
        return 0;
    }
    while (1) {
        size_t n = 0;
        if (len + 65536 >= cap) {
            char *grown = (char *)realloc(text, cap * 2);
            if (grown == NULL) {
                break;
            }
            text = grown;
            cap *= 2;
        }
        n = fread(text + len, 1, 65536, stdin);
        len += n;
        if (n == 0) {
            break;
        }
    }
    text[len] = '\0';
    engine = engine_new();
    if (engine == NULL) {
        free(text);
        return 0;
    }
    while (pos < len) {
        char cmd[64];
        char **tokens = (char **)malloc(sizeof(char *) * MAX_TOKENS);
        char *line = text + pos;
        int count = 0;
        size_t scan = pos;
        while (scan < len && text[scan] != '\n') {
            scan += 1;
        }
        text[scan] = '\0';
        pos = scan + 1;
        if (tokens == NULL) {
            break;
        }
        if (app_is_blank(line)) {
            free(tokens);
            continue;
        }
        count = app_tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            free(tokens);
            continue;
        }
        app_upper_copy(tokens[0], cmd, sizeof(cmd));
        if (strcmp(cmd, "QUIT") == 0) {
            free(tokens);
            break;
        }
        dispatch(engine, cmd, tokens + 1, count - 1, out);
        printf("%s\n", out);
        free(tokens);
    }
    game_free(&engine->game);
    free(engine);
    free(text);
    return 0;
}
