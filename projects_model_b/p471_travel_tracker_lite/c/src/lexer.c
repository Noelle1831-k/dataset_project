#include "common.h"

static const char *const COMMANDS[] = {"REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
                                       "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT"};
static const int COMMAND_COUNT = 9;

int lex_split(char *line, char **tokens, int cap) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= cap) {
            return -1;
        }
        tokens[count++] = cursor;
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

const char *lex_command(char **tokens, int count, StatusCode *status) {
    int index = 0;
    *status = ST_CMD;
    if (count <= 0) {
        return NULL;
    }
    for (index = 0; index < COMMAND_COUNT; index++) {
        if (strcmp(tokens[0], COMMANDS[index]) == 0) {
            *status = ST_OK;
            return tokens[0];
        }
    }
    return NULL;
}

const char *lex_find(const Pairs *pairs, const char *key) {
    int index = 0;
    for (index = 0; index < pairs->count; index++) {
        if (strcmp(pairs->items[index].key, key) == 0) {
            return pairs->items[index].val;
        }
    }
    return NULL;
}

StatusCode lex_pairs(char **tokens, int count, const char *const *allowed,
                     int allowed_count, Pairs *pairs) {
    int index = 0;
    pairs->count = 0;
    for (index = 1; index < count; index++) {
        char *token = tokens[index];
        char *eq = strchr(token, '=');
        int key_index = 0;
        bool known = false;
        if (eq == NULL) {
            return ST_SYNTAX;
        }
        *eq = '\0';
        if (pairs->count >= PAIR_MAX || eq[1] == '\0') {
            return ST_BAD_ARG;
        }
        for (key_index = 0; key_index < allowed_count; key_index++) {
            if (strcmp(token, allowed[key_index]) == 0) {
                known = true;
                break;
            }
        }
        if (!known || lex_find(pairs, token) != NULL) {
            return ST_BAD_ARG;
        }
        pairs->items[pairs->count].key = token;
        pairs->items[pairs->count].val = eq + 1;
        pairs->count++;
    }
    return ST_OK;
}

StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    const char *cursor = text;
    char *end = NULL;
    long long value = 0;
    if (text == NULL || *text == '\0') {
        return ST_TYPE;
    }
    if (*cursor == '-') {
        cursor++;
    }
    if (*cursor == '\0') {
        return ST_TYPE;
    }
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) {
            return ST_TYPE;
        }
        cursor++;
    }
    value = strtoll(text, &end, 10);
    if (end == NULL || *end != '\0' || value < low || value > high) {
        return ST_RANGE;
    }
    *out = (int64_t)value;
    return ST_OK;
}

StatusCode lex_word(const char *text, size_t low, size_t high, char *out, size_t cap) {
    size_t length = 0;
    size_t index = 0;
    if (text == NULL) {
        return ST_TYPE;
    }
    length = strlen(text);
    if (length < low || length > high) {
        return ST_RANGE;
    }
    for (index = 0; index < length; index++) {
        unsigned char byte = (unsigned char)text[index];
        if (!isalnum(byte) && byte != '_' && byte != '-') {
            return ST_TYPE;
        }
    }
    if (length + 1 > cap) {
        return ST_RANGE;
    }
    memcpy(out, text, length + 1);
    return ST_OK;
}

StatusCode lex_choice(const char *text, const char *const *choices, int count) {
    int index = 0;
    for (index = 0; index < count; index++) {
        if (strcmp(text, choices[index]) == 0) {
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}
