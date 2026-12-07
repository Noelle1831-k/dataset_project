#include "common.h"
static const char *MODES[] = {"BUS", "METRO", "TRAM", "RAIL"};
int dom_mode_valid(const char *mode) {
    for (int i = 0; i < 4; ++i) if (strcmp(mode, MODES[i]) == 0) return 1;
    return 0;
}
int64_t dom_score(const Route *route) {
    int64_t raw = 10000 - (int64_t)route->distance * 6 - (int64_t)route->minutes * 4
        - route->fare / 8 - (int64_t)route->transfers * 250 + (int64_t)route->comfort * 20;
    if (raw < 0) return 0;
    if (raw > 20000) return 20000;
    return raw;
}
static int number_field(const char *value, int64_t low, int64_t high, int *target) {
    int64_t parsed = 0;
    if (value == NULL || *value == '\0') return ST_BAD_ARG;
    int status = lex_int(value, low, high, &parsed);
    if (status != ST_OK) return status;
    *target = (int)parsed;
    return ST_OK;
}
int dom_register(const TokenVec *tokens, Route *route) {
    unsigned flags = 0;
    memset(route, 0, sizeof(*route));
    for (int i = 1; i < tokens->count; ++i) {
        char *key = NULL;
        char *value = NULL;
        int status = lex_split_pair(tokens->items[i], &key, &value);
        if (status != ST_OK) return ST_SYNTAX;
        unsigned bit = 0;
        if (strcmp(key, "id") == 0) bit = 1u << 0;
        else if (strcmp(key, "mode") == 0) bit = 1u << 1;
        else if (strcmp(key, "distance") == 0) bit = 1u << 2;
        else if (strcmp(key, "minutes") == 0) bit = 1u << 3;
        else if (strcmp(key, "fare") == 0) bit = 1u << 4;
        else if (strcmp(key, "transfers") == 0) bit = 1u << 5;
        else if (strcmp(key, "comfort") == 0) bit = 1u << 6;
        else return ST_BAD_ARG;
        if ((flags & bit) != 0) return ST_BAD_ARG;
        flags |= bit;
        if (bit == (1u << 0)) status = lex_id(value, route->id, sizeof(route->id));
        else if (bit == (1u << 1)) {
            status = lex_mode(value, route->mode, sizeof(route->mode));
            if (status == ST_OK && !dom_mode_valid(route->mode)) status = ST_BAD_ARG;
        } else if (bit == (1u << 2)) status = number_field(value, 1, 1000, &route->distance);
        else if (bit == (1u << 3)) status = number_field(value, 1, 1440, &route->minutes);
        else if (bit == (1u << 4)) status = number_field(value, 0, 100000, &route->fare);
        else if (bit == (1u << 5)) status = number_field(value, 0, 10, &route->transfers);
        else status = number_field(value, 0, 100, &route->comfort);
        if (status != ST_OK) return status;
    }
    return flags == 127u ? ST_OK : ST_BAD_ARG;
}
int dom_update(const TokenVec *tokens, Route *route) {
    unsigned flags = 0;
    Route next = *route;
    for (int i = 1; i < tokens->count; ++i) {
        char *key = NULL;
        char *value = NULL;
        int status = lex_split_pair(tokens->items[i], &key, &value);
        if (status != ST_OK) return ST_SYNTAX;
        if (strcmp(key, "id") == 0) continue;
        unsigned bit = 0;
        if (strcmp(key, "mode") == 0) bit = 1u << 0;
        else if (strcmp(key, "distance") == 0) bit = 1u << 1;
        else if (strcmp(key, "minutes") == 0) bit = 1u << 2;
        else if (strcmp(key, "fare") == 0) bit = 1u << 3;
        else if (strcmp(key, "transfers") == 0) bit = 1u << 4;
        else if (strcmp(key, "comfort") == 0) bit = 1u << 5;
        else return ST_BAD_ARG;
        if ((flags & bit) != 0) return ST_BAD_ARG;
        flags |= bit;
        if (bit == (1u << 0)) {
            status = lex_mode(value, next.mode, sizeof(next.mode));
            if (status == ST_OK && !dom_mode_valid(next.mode)) status = ST_BAD_ARG;
        } else if (bit == (1u << 1)) status = number_field(value, 1, 1000, &next.distance);
        else if (bit == (1u << 2)) status = number_field(value, 1, 1440, &next.minutes);
        else if (bit == (1u << 3)) status = number_field(value, 0, 100000, &next.fare);
        else if (bit == (1u << 4)) status = number_field(value, 0, 10, &next.transfers);
        else status = number_field(value, 0, 100, &next.comfort);
        if (status != ST_OK) return status;
    }
    if (flags == 0) return ST_BAD_ARG;
    *route = next;
    return ST_OK;
}
const char *dom_status_text(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_SYNTAX: return "SYNTAX";
        case ST_TYPE: return "TYPE";
        case ST_RANGE: return "RANGE";
        case ST_EXISTS: return "EXISTS";
        case ST_NO_HISTORY: return "NO_HISTORY";
        default: return "SYNTAX";
    }
}
