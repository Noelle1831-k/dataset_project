#include "common.h"

int lex_split(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return -1;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

StatusCode lex_decode_fields(char *tokens[], int start, int total,
                             LexFields *fields) {
    fields->count = 0;
    for (int index = start; index < total; index++) {
        char *equals = strchr(tokens[index], '=');
        if (equals == NULL) {
            return ST_BAD_ARG;
        }
        *equals = '\0';
        const char *key = tokens[index];
        const char *value = equals + 1;
        if (*key == '\0' || *value == '\0') {
            return ST_BAD_ARG;
        }
        if (fields->count >= LEX_FIELD_MAX) {
            return ST_BAD_ARG;
        }
        for (int prior = 0; prior < fields->count; prior++) {
            if (strcmp(fields->items[prior].key, key) == 0) {
                return ST_BAD_ARG;
            }
        }
        fields->items[fields->count].key = key;
        fields->items[fields->count].value = value;
        fields->count++;
    }
    return ST_OK;
}

StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || *text == '\0') {
        return ST_BAD_ARG;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (text[index] == '\0') {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    for (; text[index] != '\0'; index++) {
        char letter = text[index];
        if (letter < '0' || letter > '9') {
            return ST_BAD_ARG;
        }
        int digit = letter - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return ST_RANGE;
        }
        value = value * 10 + digit;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_require(const LexFields *fields, const char *const names[],
                       int count, const char *values[]) {
    if (fields->count != count) {
        return ST_BAD_ARG;
    }
    for (int wanted = 0; wanted < count; wanted++) {
        int found = -1;
        for (int index = 0; index < fields->count; index++) {
            if (strcmp(fields->items[index].key, names[wanted]) == 0) {
                found = index;
                break;
            }
        }
        if (found < 0) {
            return ST_BAD_ARG;
        }
        values[wanted] = fields->items[found].value;
    }
    return ST_OK;
}

StatusCode lex_no_extra(int total, int start) {
    return total > start ? ST_BAD_ARG : ST_OK;
}

const char *lex_status_text(StatusCode code) {
    switch (code) {
    case ST_BAD_ARG:
        return "ERR ARGS";
    case ST_RANGE:
        return "ERR RANGE";
    case ST_NO_GAME:
        return "ERR NO_GAME";
    case ST_GAME_OVER:
        return "ERR GAME_OVER";
    case ST_BOUNDS:
        return "ERR BOUNDS";
    case ST_ADJACENCY:
        return "ERR ADJACENCY";
    case ST_NO_MATCH:
        return "ERR NO_MATCH";
    case ST_UNDO_EMPTY:
        return "ERR UNDO_EMPTY";
    case ST_COLOR:
        return "ERR COLOR";
    case ST_UNKNOWN:
        return "ERR UNKNOWN";
    case ST_MEM:
        return "ERR MEM";
    case ST_OK:
    default:
        return "ERR ARGS";
    }
}
