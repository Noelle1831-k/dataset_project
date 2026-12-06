#include "app.h"

static const char *const TERRAINS[5] = {"PLAIN", "FOREST", "HILL", "SWAMP", "MOUNTAIN"};
static const char *const BUILDINGS[4] = {"FARM", "MINE", "MILL", "BARRACKS"};
static const char *const UNITS[3] = {"INF", "ARCH", "CAV"};

static void to_upper(char *text) {
    for (int index = 0; text[index] != '\0'; index += 1) {
        if (text[index] >= 'a' && text[index] <= 'z') {
            text[index] = (char)(text[index] - 32);
        }
    }
}

static bool is_error(const char *text) {
    return text != NULL && strncmp(text, "ERR", 3) == 0;
}

static const char *handle_add(Store *store, History *state, const Tokens *tokens) {
    if (tokens->count != 8) {
        return "ERR SYNTAX";
    }
    char terrain[TOKEN_LEN];
    if (!parser_parse_enum(tokens->items[3], TERRAINS, 5, terrain)) {
        return "ERR ARG";
    }
    if (!parser_valid_name(tokens->items[1]) || !parser_valid_name(tokens->items[2])) {
        return "ERR ARG";
    }
    ll values[4];
    for (int slot = 0; slot < 4; slot += 1) {
        if (!parser_parse_int(tokens->items[4 + slot], &values[slot])) {
            return "ERR ARG";
        }
    }
    Snapshot snap;
    store_capture(store, &snap);
    const char *result = mutations_add(store, tokens->items[1], tokens->items[2], terrain,
                                       values[0], values[1], values[2], values[3]);
    if (!is_error(result)) {
        history_push(state, &snap);
    }
    return result;
}

static const char *handle_build(Store *store, History *state, const Tokens *tokens) {
    if (tokens->count != 4) {
        return "ERR SYNTAX";
    }
    char kind[TOKEN_LEN];
    ll count = 0;
    if (!parser_parse_enum(tokens->items[2], BUILDINGS, 4, kind)) {
        return "ERR ARG";
    }
    if (!parser_parse_int(tokens->items[3], &count)) {
        return "ERR ARG";
    }
    Snapshot snap;
    store_capture(store, &snap);
    const char *result = mutations_build(store, tokens->items[1], kind, count);
    if (!is_error(result)) {
        history_push(state, &snap);
    }
    return result;
}

static const char *handle_train(Store *store, History *state, const Tokens *tokens) {
    if (tokens->count != 4) {
        return "ERR SYNTAX";
    }
    char unit[TOKEN_LEN];
    ll units = 0;
    if (!parser_parse_enum(tokens->items[2], UNITS, 3, unit)) {
        return "ERR ARG";
    }
    if (!parser_parse_int(tokens->items[3], &units)) {
        return "ERR ARG";
    }
    Snapshot snap;
    store_capture(store, &snap);
    const char *result = mutations_train(store, tokens->items[1], unit, units);
    if (!is_error(result)) {
        history_push(state, &snap);
    }
    return result;
}

static const char *handle_battle(Store *store, History *state, const Tokens *tokens) {
    if (tokens->count != 4) {
        return "ERR SYNTAX";
    }
    ll units = 0;
    if (!parser_parse_int(tokens->items[3], &units)) {
        return "ERR ARG";
    }
    Snapshot snap;
    store_capture(store, &snap);
    const char *result = mutations_battle(store, tokens->items[1], tokens->items[2], units);
    if (!is_error(result)) {
        history_push(state, &snap);
    }
    return result;
}

static const char *handle_tick(Store *store, History *state, const Tokens *tokens) {
    if (tokens->count != 2) {
        return "ERR SYNTAX";
    }
    ll turns = 0;
    if (!parser_parse_int(tokens->items[1], &turns) || turns < 1 || turns > 99) {
        return "ERR ARG";
    }
    Snapshot snap;
    store_capture(store, &snap);
    const char *result = mutations_tick(store, turns);
    if (!is_error(result)) {
        history_push(state, &snap);
    }
    return result;
}

static const char *execute(Store *store, History *state, const Tokens *tokens) {
    char command[TOKEN_LEN];
    strcpy(command, tokens->items[0]);
    to_upper(command);
    if (strcmp(command, "ADD") == 0) {
        return handle_add(store, state, tokens);
    }
    if (strcmp(command, "BUILD") == 0) {
        return handle_build(store, state, tokens);
    }
    if (strcmp(command, "TRAIN") == 0) {
        return handle_train(store, state, tokens);
    }
    if (strcmp(command, "BATTLE") == 0) {
        return handle_battle(store, state, tokens);
    }
    if (strcmp(command, "TICK") == 0) {
        return handle_tick(store, state, tokens);
    }
    if (strcmp(command, "UNDO") == 0) {
        if (tokens->count > 2) {
            return "ERR SYNTAX";
        }
        ll steps = 1;
        if (tokens->count == 2 && !parser_parse_int(tokens->items[1], &steps)) {
            return "ERR ARG";
        }
        return history_undo(state, store, steps);
    }
    if (strcmp(command, "STATE") == 0) {
        if (tokens->count > 2) {
            return "ERR SYNTAX";
        }
        bool with_id = tokens->count == 2;
        return query_state(store, with_id ? tokens->items[1] : "", with_id);
    }
    if (strcmp(command, "RANK") == 0) {
        if (tokens->count != 2) {
            return "ERR SYNTAX";
        }
        ll limit = 0;
        if (!parser_parse_int(tokens->items[1], &limit)) {
            return "ERR ARG";
        }
        return ranking_rank(store, limit);
    }
    if (strcmp(command, "STATS") == 0) {
        if (tokens->count != 1) {
            return "ERR SYNTAX";
        }
        return analytics_stats(store, (ll)history_depth(state), history_total(state));
    }
    return "ERR SYNTAX";
}

int main(void) {
    static Store store;
    static History state;
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        parser_tokenize(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        char command[TOKEN_LEN];
        strcpy(command, tokens.items[0]);
        to_upper(command);
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        printf("%s\n", execute(&store, &state, &tokens));
    }
    return 0;
}
