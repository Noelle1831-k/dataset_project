#include "app.h"

static char error_buffer[16];

static void print_error(const char *code) {
    printf("ERR %s\n", code);
}

static const char *carry_error(const char *code) {
    strcpy(error_buffer, code);
    return error_buffer;
}

static void to_upper(char *text) {
    size_t index = 0;
    while (text[index] != '\0') {
        if (text[index] >= 'a' && text[index] <= 'z') {
            text[index] = (char)(text[index] - 'a' + 'A');
        }
        index += 1;
    }
}

static const char *handle_init(GameState *state, char tokens[][MAX_TOKEN], int count) {
    if (count != 5) {
        return "ARGS";
    }
    int values[4];
    int index = 0;
    while (index < 4) {
        if (!parser_parse_bounded(tokens[index + 1], -1000, 1000, &values[index])) {
            return "SYNTAX";
        }
        index += 1;
    }
    if (values[0] < 10 || values[0] > 1000 || values[1] < 10 || values[1] > 1000) {
        return "DOMAIN";
    }
    if (values[2] < 0 || values[2] > SHIELD_CAP || values[3] < 1 || values[3] > LASER_CAP) {
        return "DOMAIN";
    }
    mutations_init_game(state, values[0], values[1], values[2], values[3]);
    printf("OK INIT tick=0 score=0\n");
    return NULL;
}

static const char *handle_spawn(GameState *state, char tokens[][MAX_TOKEN], int count) {
    if (count != 7) {
        return "ARGS";
    }
    char kind = '\0';
    char entity_id[MAX_ID + 1];
    int x_value = 0;
    int y_value = 0;
    int hp = 0;
    int threat = 0;
    if (!parser_parse_kind(tokens[1], &kind) || !parser_parse_id(tokens[2], entity_id)) {
        return "SYNTAX";
    }
    if (!parser_parse_coord(tokens[3], &x_value) || !parser_parse_coord(tokens[4], &y_value)) {
        return "SYNTAX";
    }
    if (!parser_parse_bounded(tokens[5], 1, 100, &hp)) {
        return "SYNTAX";
    }
    if (!parser_parse_bounded(tokens[6], 0, 20, &threat)) {
        return "SYNTAX";
    }
    const char *code = mutations_spawn(state, kind, entity_id, x_value, y_value, hp, threat);
    if (code != NULL) {
        return code;
    }
    printf("OK SPAWN %s kind=%c count=%d\n", entity_id, kind, state->entity_count);
    return NULL;
}

static const char *handle_fire(GameState *state, char tokens[][MAX_TOKEN], int count) {
    if (count != 3) {
        return "ARGS";
    }
    char entity_id[MAX_ID + 1];
    int power = 0;
    if (!parser_parse_id(tokens[1], entity_id)) {
        return "SYNTAX";
    }
    if (!parser_parse_bounded(tokens[2], 1, 5, &power)) {
        return "SYNTAX";
    }
    FireResult result;
    if (!mutations_fire(state, entity_id, power, &result)) {
        return carry_error(result.err[0] != '\0' ? result.err : "NO_TARGET");
    }
    printf("FIRE %s damage=%d hp=%d killed=%d energy=%d score=%d tick=%d\n",
           entity_id, result.damage, result.hp, result.killed ? 1 : 0,
           state->ship.energy, state->score, state->tick);
    return NULL;
}

static const char *handle_move(GameState *state, char tokens[][MAX_TOKEN], int count) {
    if (count != 3) {
        return "ARGS";
    }
    int dx = 0;
    int dy = 0;
    if (!parser_parse_step(tokens[1], &dx) || !parser_parse_step(tokens[2], &dy)) {
        return "SYNTAX";
    }
    if (dx == 0 && dy == 0) {
        return "ARGS";
    }
    MoveResult result;
    if (!mutations_move(state, dx, dy, &result)) {
        return carry_error(result.err[0] != '\0' ? result.err : "BOUNDS");
    }
    const char *collected = result.collected ? result.collected_id : "none";
    printf("MOVE x=%d y=%d hull=%d shield=%d energy=%d tick=%d collect=%s\n",
           result.x, result.y, state->ship.hull, state->ship.shield,
           state->ship.energy, state->tick, collected);
    return NULL;
}

static const char *handle_shield(GameState *state, char tokens[][MAX_TOKEN], int count) {
    if (count != 2) {
        return "ARGS";
    }
    int amount = 0;
    if (!parser_parse_bounded(tokens[1], 1, 20, &amount)) {
        return "SYNTAX";
    }
    const char *code = mutations_raise_shield(state, amount);
    if (code != NULL) {
        return code;
    }
    printf("SHIELD shield=%d energy=%d hull=%d tick=%d\n",
           state->ship.shield, state->ship.energy, state->ship.hull, state->tick);
    return NULL;
}

static const char *handle_undo(GameState *state, char tokens[][MAX_TOKEN], int count) {
    if (count != 2) {
        return "ARGS";
    }
    int amount = 0;
    if (!parser_parse_bounded(tokens[1], 1, MAX_HISTORY, &amount)) {
        return "SYNTAX";
    }
    const char *code = history_undo(state, amount);
    if (code != NULL) {
        return code;
    }
    printf("UNDO n=%d tick=%d\n", amount, state->tick);
    return NULL;
}

static const char *handle_query(GameState *state, char tokens[][MAX_TOKEN], int count) {
    if (count < 2) {
        return "ARGS";
    }
    to_upper(tokens[1]);
    if (strcmp(tokens[1], "STATE") == 0 && count == 2) {
        query_state(state);
        return NULL;
    }
    if (strcmp(tokens[1], "LIST") == 0 && count == 2) {
        query_list(state);
        return NULL;
    }
    if (strcmp(tokens[1], "RANK") == 0 && count == 2) {
        query_rank(state);
        return NULL;
    }
    if (strcmp(tokens[1], "STATS") == 0 && count == 2) {
        query_stats(state);
        return NULL;
    }
    if (strcmp(tokens[1], "NEAR") == 0 && count == 5) {
        int x_value = 0;
        int y_value = 0;
        int radius = 0;
        if (!parser_parse_coord(tokens[2], &x_value)) {
            return "SYNTAX";
        }
        if (!parser_parse_coord(tokens[3], &y_value)) {
            return "SYNTAX";
        }
        if (!parser_parse_bounded(tokens[4], 0, 200, &radius)) {
            return "SYNTAX";
        }
        query_near(state, x_value, y_value, radius);
        return NULL;
    }
    return "QUERY";
}

static void execute(GameState *state, int *ready, char tokens[][MAX_TOKEN], int count) {
    to_upper(tokens[0]);
    if (strcmp(tokens[0], "INIT") == 0) {
        const char *code = handle_init(state, tokens, count);
        if (code != NULL) {
            print_error(code);
        } else {
            *ready = 1;
        }
        return;
    }
    if (!*ready) {
        print_error("NO_INIT");
        return;
    }
    const char *code = NULL;
    if (strcmp(tokens[0], "SPAWN") == 0) {
        code = handle_spawn(state, tokens, count);
    } else if (strcmp(tokens[0], "FIRE") == 0) {
        code = handle_fire(state, tokens, count);
    } else if (strcmp(tokens[0], "MOVE") == 0) {
        code = handle_move(state, tokens, count);
    } else if (strcmp(tokens[0], "SHIELD") == 0) {
        code = handle_shield(state, tokens, count);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        code = handle_undo(state, tokens, count);
    } else if (strcmp(tokens[0], "QUERY") == 0) {
        code = handle_query(state, tokens, count);
    } else {
        code = "UNKNOWN";
    }
    if (code != NULL) {
        print_error(code);
    }
}

int main(void) {
    GameState state;
    memset(&state, 0, sizeof(GameState));
    int ready = 0;
    char line[4096];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = parser_tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        to_upper(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        execute(&state, &ready, tokens, count);
    }
    return 0;
}
