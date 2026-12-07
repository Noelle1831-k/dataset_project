#include "common.h"

const char *status_message(StatusCode code) {
    switch (code) {
    case ST_SYNTAX: return "SYNTAX";
    case ST_BAD_ARG: return "BAD_ARG";
    case ST_UNKNOWN: return "UNKNOWN_CMD";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_BOUNDS: return "BOUNDS";
    case ST_WALL: return "WALL";
    case ST_EMPTY: return "EMPTY";
    case ST_STATE: return "STATE";
    default: return "INTERNAL";
    }
}

const char *lex_field(const Parsed *parsed, const char *key) {
    int index;
    for (index = 0; index < parsed->field_count; ++index) {
        if (strcmp(parsed->keys[index], key) == 0) {
            return parsed->values[index];
        }
    }
    return NULL;
}

bool lex_has_key(const Parsed *parsed, const char *key) {
    return lex_field(parsed, key) != NULL;
}

StatusCode lex_require_keys(const Parsed *parsed, const char *const *required,
                            int required_count, const char *const *optional,
                            int optional_count) {
    int index;
    int extra;
    for (index = 0; index < required_count; ++index) {
        if (!lex_has_key(parsed, required[index])) {
            return ST_BAD_ARG;
        }
    }
    for (extra = 0; extra < parsed->field_count; ++extra) {
        int known = 0;
        for (index = 0; index < required_count; ++index) {
            if (strcmp(parsed->keys[extra], required[index]) == 0) {
                known = 1;
            }
        }
        for (index = 0; index < optional_count; ++index) {
            if (strcmp(parsed->keys[extra], optional[index]) == 0) {
                known = 1;
            }
        }
        if (!known) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}

bool lex_parse_line(const char *line, Parsed *parsed, StatusCode *error) {
    char working[LINE_CAP];
    char *token;
    size_t length;
    size_t begin = 0;
    int fields = 0;
    memset(parsed, 0, sizeof(*parsed));
    snprintf(working, sizeof(working), "%s", line);
    length = strlen(working);
    while (begin < length && isspace((unsigned char)working[begin])) {
        ++begin;
    }
    while (length > begin && isspace((unsigned char)working[length - 1])) {
        --length;
    }
    working[length] = '\0';
    token = strtok(working + begin, " \t\r\n");
    if (token == NULL) {
        *error = ST_SYNTAX;
        return false;
    }
    snprintf(parsed->command, sizeof(parsed->command), "%s", token);
    for (length = 0; length < strlen(parsed->command); ++length) {
        if (!isalpha((unsigned char)parsed->command[length])) {
            *error = ST_SYNTAX;
            return false;
        }
        parsed->command[length] = (char)toupper((unsigned char)parsed->command[length]);
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equal;
        size_t key_length;
        if (fields >= MAX_FIELDS) {
            *error = ST_SYNTAX;
            return false;
        }
        equal = strchr(token, '=');
        if (equal == NULL || strchr(equal + 1, '=') != NULL || equal == token || *(equal + 1) == '\0') {
            *error = ST_SYNTAX;
            return false;
        }
        key_length = (size_t)(equal - token);
        if (key_length >= sizeof(parsed->keys[0])) {
            *error = ST_SYNTAX;
            return false;
        }
        memcpy(parsed->keys[fields], token, key_length);
        parsed->keys[fields][key_length] = '\0';
        for (size_t index = 0; index < key_length; ++index) {
            char ch = parsed->keys[fields][index];
            if (!isalnum((unsigned char)ch) && ch != '_') {
                *error = ST_SYNTAX;
                return false;
            }
            parsed->keys[fields][index] = (char)tolower((unsigned char)ch);
        }
        for (int prior = 0; prior < fields; ++prior) {
            if (strcmp(parsed->keys[prior], parsed->keys[fields]) == 0) {
                *error = ST_SYNTAX;
                return false;
            }
        }
        snprintf(parsed->values[fields], sizeof(parsed->values[0]), "%s", equal + 1);
        fields += 1;
    }
    parsed->field_count = fields;
    return true;
}

StatusCode lex_parse_int(const char *value, int64_t low, int64_t high, int64_t *out) {
    size_t begin = value[0] == '-' ? 1 : 0;
    int64_t number = 0;
    if (value[begin] == '\0') {
        return ST_BAD_ARG;
    }
    for (size_t index = begin; value[index] != '\0'; ++index) {
        int digit;
        if (!isdigit((unsigned char)value[index])) {
            return ST_BAD_ARG;
        }
        digit = value[index] - '0';
        if (number > (INT64_MAX - digit) / 10) {
            return ST_BAD_ARG;
        }
        number = number * 10 + digit;
    }
    if (begin == 1) {
        number = -number;
    }
    if (number < low || number > high) {
        return ST_BAD_ARG;
    }
    *out = number;
    return ST_OK;
}

StatusCode lex_parse_cell(const char *value, int height, int width, int *row, int *col) {
    const char *comma = strchr(value, ',');
    char left[64];
    char right[64];
    size_t left_length;
    int64_t parsed_row;
    int64_t parsed_col;
    if (comma == NULL || strchr(comma + 1, ',') != NULL) {
        return ST_BAD_ARG;
    }
    left_length = (size_t)(comma - value);
    if (left_length >= sizeof(left) || strlen(comma + 1) >= sizeof(right)) {
        return ST_BAD_ARG;
    }
    memcpy(left, value, left_length);
    left[left_length] = '\0';
    snprintf(right, sizeof(right), "%s", comma + 1);
    if (lex_parse_int(left, 0, height - 1, &parsed_row) != ST_OK ||
        lex_parse_int(right, 0, width - 1, &parsed_col) != ST_OK) {
        return ST_BAD_ARG;
    }
    *row = (int)parsed_row;
    *col = (int)parsed_col;
    return ST_OK;
}

StatusCode lex_direction(const char *value, char *out) {
    char direction = (char)toupper((unsigned char)value[0]);
    if (value[0] == '\0' || value[1] != '\0' ||
        (direction != 'N' && direction != 'E' && direction != 'S' && direction != 'W')) {
        return ST_BAD_ARG;
    }
    *out = direction;
    return ST_OK;
}
