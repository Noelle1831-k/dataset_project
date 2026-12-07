#include "common.h"

const char *st_name(StatusCode status) {
    switch (status) {
    case ST_BAD_ARG:
        return "BAD_ARG";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_EMPTY:
        return "EMPTY";
    case ST_RANGE:
        return "RANGE";
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_DUPLICATE:
        return "DUPLICATE";
    case ST_UNKNOWN:
        return "UNKNOWN_CMD";
    case ST_MEMORY:
        return "MEMORY";
    case ST_OK:
    default:
        return "OK";
    }
}

void lex_parse_line(char *raw, SplitLine *line) {
    char *tokens[SPLIT_MAX_TOKENS];
    int token_count = 0;
    char *cursor = raw;
    memset(line, 0, sizeof(*line));
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor += 1;
    }
    if (*cursor == '\0') {
        line->blank = true;
        return;
    }
    while (*cursor != '\0' && token_count < SPLIT_MAX_TOKENS) {
        tokens[token_count++] = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
    }
    size_t command_length = strlen(tokens[0]);
    if (command_length > sizeof(line->command) - 1) {
        command_length = sizeof(line->command) - 1;
    }
    memcpy(line->command, tokens[0], command_length);
    line->command[command_length] = '\0';
    for (size_t index = 0; index < command_length; index += 1) {
        line->command[index] = (char)toupper((unsigned char)line->command[index]);
    }
    for (int index = 1; index < token_count; index += 1) {
        line->args[line->argc++] = tokens[index];
    }
}

bool lex_valid_text(const char *value, size_t limit) {
    size_t length = strlen(value);
    if (length == 0 || length > limit) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        int code = (int)(unsigned char)value[index];
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

void lex_lower(const char *source, char *target, size_t capacity) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < capacity) {
        target[index] = (char)tolower((unsigned char)source[index]);
        index += 1;
    }
    target[index] = '\0';
}

int lex_pair_find(const Pair *pairs, int count, const char *key) {
    for (int index = 0; index < count; index += 1) {
        if (strcmp(pairs[index].key, key) == 0) {
            return index;
        }
    }
    return -1;
}

bool lex_decode_pairs(char *const *tokens, int count, Pair *pairs, int *pair_count,
                      StatusCode *status) {
    if (count > PAIR_MAX_COUNT) {
        *status = ST_SYNTAX;
        return false;
    }
    *pair_count = 0;
    for (int index = 0; index < count; index += 1) {
        char *token = tokens[index];
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals != strrchr(token, '=') ||
            equals[1] == '\0') {
            *status = ST_SYNTAX;
            return false;
        }
        size_t key_length = (size_t)(equals - token);
        if (key_length == 0 || key_length > MAX_KEY_LEN) {
            *status = ST_SYNTAX;
            return false;
        }
        char key[MAX_KEY_LEN + 1];
        for (size_t offset = 0; offset < key_length; offset += 1) {
            char character = (char)tolower((unsigned char)token[offset]);
            if (!((character >= 'a' && character <= 'z') || character == '_')) {
                *status = ST_SYNTAX;
                return false;
            }
            key[offset] = character;
        }
        key[key_length] = '\0';
        const char *value = equals + 1;
        if (!lex_valid_text(value, MAX_VALUE_LEN)) {
            *status = ST_SYNTAX;
            return false;
        }
        for (int prior = 0; prior < *pair_count; prior += 1) {
            if (strcmp(pairs[prior].key, key) == 0) {
                *status = ST_SYNTAX;
                return false;
            }
        }
        memcpy(pairs[*pair_count].key, key, key_length + 1);
        size_t value_length = strlen(value);
        memcpy(pairs[*pair_count].value, value, value_length + 1);
        *pair_count += 1;
    }
    return true;
}

bool lex_decode_int(const char *text, int64_t low, int64_t high,
                    int64_t *value, StatusCode *status) {
    size_t length = strlen(text);
    if (length == 0 || length > INT_TEXT_LIMIT) {
        *status = ST_RANGE;
        return false;
    }
    size_t index = text[0] == '-' ? 1 : 0;
    if (index == length) {
        *status = ST_SYNTAX;
        return false;
    }
    for (size_t position = index; position < length; position += 1) {
        if (text[position] < '0' || text[position] > '9') {
            *status = ST_SYNTAX;
            return false;
        }
    }
    int64_t decoded = 0;
    for (size_t position = index; position < length; position += 1) {
        decoded = decoded * 10 + (text[position] - '0');
    }
    if (index == 1) {
        decoded = -decoded;
    }
    if (decoded < low || decoded > high) {
        *status = ST_RANGE;
        return false;
    }
    *value = decoded;
    return true;
}
