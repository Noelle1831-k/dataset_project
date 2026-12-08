#include "common.h"

const char *const MODE_NAMES[MODE_COUNT] = {
    "CAR", "BUS", "TRAIN", "BIKE", "WALK", "FERRY"
};

static void dom_copy_token(char *target, size_t size, const char *source) {
    size_t length = strlen(source);
    if (length >= size) length = size - 1;
    memcpy(target, source, length);
    target[length] = '\0';
}

int dom_mode_valid(const char *mode) {
    for (int i = 0; i < MODE_COUNT; ++i) {
        if (strcmp(mode, MODE_NAMES[i]) == 0) return 1;
    }
    return 0;
}

int64_t dom_mode_penalty(const char *mode) {
    if (strcmp(mode, "CAR") == 0) return 500;
    if (strcmp(mode, "BUS") == 0) return 200;
    if (strcmp(mode, "TRAIN") == 0) return 100;
    if (strcmp(mode, "WALK") == 0) return 50;
    if (strcmp(mode, "FERRY") == 0) return 300;
    return 0;
}

int64_t dom_score(const Route *route) {
    int64_t raw = 10000 - 4 * route->duration - route->cost / 50
                - 180 * route->transfers - dom_mode_penalty(route->mode);
    if (raw < 0) return 0;
    if (raw > 10000) return 10000;
    return raw;
}

StatusCode dom_parse_route(char tokens[][MAX_TOKEN], int count, Route *out) {
    int64_t km, minutes, cents, transfers;
    if (count != 8) return ST_SYNTAX;
    if (!lex_identifier(tokens[0]) || !lex_identifier(tokens[1]) ||
        !lex_identifier(tokens[2]) || !dom_mode_valid(tokens[6])) {
        return ST_BAD_ARG;
    }
    if (lex_integer(tokens[3], 1, 100000, &km) != ST_OK ||
        lex_integer(tokens[4], 1, 100000, &minutes) != ST_OK ||
        lex_integer(tokens[5], 0, 10000000, &cents) != ST_OK ||
        lex_integer(tokens[7], 0, 20, &transfers) != ST_OK) {
        return ST_BAD_ARG;
    }
    Route route;
    memset(&route, 0, sizeof(route));
    dom_copy_token(route.id, MAX_TOKEN, tokens[0]);
    dom_copy_token(route.origin, MAX_TOKEN, tokens[1]);
    dom_copy_token(route.destination, MAX_TOKEN, tokens[2]);
    dom_copy_token(route.mode, sizeof(route.mode), tokens[6]);
    route.distance = km;
    route.duration = minutes;
    route.cost = cents;
    route.transfers = transfers;
    *out = route;
    return ST_OK;
}

StatusCode dom_parse_update(char tokens[][MAX_TOKEN], int count, RouteUpdate *out) {
    RouteUpdate update;
    memset(&update, 0, sizeof(update));
    if (count < 2 || !lex_identifier(tokens[0])) return ST_SYNTAX;
    for (int i = 1; i < count; ++i) {
        char *equals = strchr(tokens[i], '=');
        if (equals == NULL || equals == tokens[i] || equals[1] == '\0') return ST_BAD_ARG;
        char key[16];
        size_t key_length = (size_t)(equals - tokens[i]);
        if (key_length >= sizeof(key)) return ST_BAD_ARG;
        memcpy(key, tokens[i], key_length);
        key[key_length] = '\0';
        const char *raw = equals + 1;
        int64_t value;
        if (strcmp(key, "distance") == 0) {
            if (update.has_distance || lex_integer(raw, 1, 100000, &value) != ST_OK) return ST_BAD_ARG;
            update.has_distance = 1; update.distance = value;
        } else if (strcmp(key, "duration") == 0) {
            if (update.has_duration || lex_integer(raw, 1, 100000, &value) != ST_OK) return ST_BAD_ARG;
            update.has_duration = 1; update.duration = value;
        } else if (strcmp(key, "cost") == 0) {
            if (update.has_cost || lex_integer(raw, 0, 10000000, &value) != ST_OK) return ST_BAD_ARG;
            update.has_cost = 1; update.cost = value;
        } else if (strcmp(key, "transfers") == 0) {
            if (update.has_transfers || lex_integer(raw, 0, 20, &value) != ST_OK) return ST_BAD_ARG;
            update.has_transfers = 1; update.transfers = value;
        } else if (strcmp(key, "mode") == 0) {
            if (update.has_mode || !dom_mode_valid(raw)) return ST_BAD_ARG;
            update.has_mode = 1;
            dom_copy_token(update.mode, sizeof(update.mode), raw);
        } else {
            return ST_BAD_ARG;
        }
    }
    if (!update.has_distance && !update.has_duration && !update.has_cost &&
        !update.has_transfers && !update.has_mode) return ST_BAD_ARG;
    *out = update;
    return ST_OK;
}

Route dom_apply_update(const Route *route, const RouteUpdate *fields) {
    Route fresh = *route;
    if (fields->has_distance) fresh.distance = fields->distance;
    if (fields->has_duration) fresh.duration = fields->duration;
    if (fields->has_cost) fresh.cost = fields->cost;
    if (fields->has_transfers) fresh.transfers = fields->transfers;
    if (fields->has_mode) dom_copy_token(fresh.mode, sizeof(fresh.mode), fields->mode);
    return fresh;
}
