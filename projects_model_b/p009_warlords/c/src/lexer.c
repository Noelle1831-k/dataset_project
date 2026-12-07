#include "common.h"

void lex_tokenize(const char *line, TokenList *out) {
    const char *cursor = line;
    out->count = 0;
    while (*cursor != '\0' && out->count < WR_MAX_TOKENS) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < WR_TOKEN_LEN - 1) {
                out->tokens[out->count][length] = *cursor;
                length++;
            }
            cursor++;
        }
        out->tokens[out->count][length] = '\0';
        out->count++;
    }
}

bool lex_parse_i64(const char *token, int64_t *out) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (token[index] == '+' || token[index] == '-') {
        sign = token[index] == '-' ? -1 : 1;
        index++;
    }
    if (token[index] == '\0') {
        return false;
    }
    int64_t value = 0;
    for (; token[index] != '\0'; index++) {
        unsigned char ch = (unsigned char)token[index];
        if (!isdigit(ch)) {
            return false;
        }
        int64_t digit = (int64_t)(ch - '0');
        if (value > (INT64_MAX - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    *out = sign * value;
    return true;
}

bool lex_in_range(int64_t value, int64_t low, int64_t high) {
    return value >= low && value <= high;
}

bool lex_valid_name(const char *name) {
    size_t length = strlen(name);
    if (length < 1 || length > 12) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        unsigned char ch = (unsigned char)name[index];
        if (!(isalnum(ch) || ch == '_')) {
            return false;
        }
    }
    return true;
}

Terrain lex_terrain_at(int index) {
    switch (index) {
        case 0: return TER_PLAINS;
        case 1: return TER_FOREST;
        case 2: return TER_HILLS;
        case 3: return TER_DESERT;
        default: return TER_COAST;
    }
}

const char *lex_terrain_name(Terrain terrain) {
    switch (terrain) {
        case TER_PLAINS: return "PLAINS";
        case TER_FOREST: return "FOREST";
        case TER_HILLS: return "HILLS";
        case TER_DESERT: return "DESERT";
        case TER_COAST: return "COAST";
    }
    return "PLAINS";
}

bool lex_parse_terrain(const char *token, Terrain *out) {
    for (int index = 0; index < 5; index++) {
        Terrain candidate = lex_terrain_at(index);
        if (strcmp(token, lex_terrain_name(candidate)) == 0) {
            *out = candidate;
            return true;
        }
    }
    return false;
}

const char *lex_status_name(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ARGS";
        case ST_BAD_RANGE: return "RANGE";
        case ST_BAD_NAME: return "NAME";
        case ST_BAD_TERRAIN: return "TERRAIN";
        case ST_EXISTS: return "EXISTS";
        case ST_CAPACITY: return "CAPACITY";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_STATE: return "STATE";
        case ST_FUNDS: return "FUNDS";
        case ST_LIMIT: return "LIMIT";
        case ST_TROOPS: return "TROOPS";
        case ST_EMPTY: return "EMPTY";
        case ST_UNKNOWN: return "UNKNOWN";
    }
    return "UNKNOWN";
}
