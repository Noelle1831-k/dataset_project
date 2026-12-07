#include "common.h"

bool lex_parse_i64(const char *text, int64_t *value) {
    const char *cursor = text;
    bool negative = false;
    int64_t parsed = 0;
    if (cursor == NULL || *cursor == '\0') {
        return false;
    }
    if (*cursor == '-') {
        negative = true;
        cursor++;
    }
    if (*cursor == '\0') {
        return false;
    }
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) {
            return false;
        }
        int digit = *cursor - '0';
        if (parsed > (INT64_MAX - digit) / 10) {
            return false;
        }
        parsed = parsed * 10 + digit;
        cursor++;
    }
    *value = negative ? -parsed : parsed;
    return true;
}

bool lex_valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length >= MAX_ID) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_valid_key(const char *text) {
    if (*text == '\0') {
        return false;
    }
    for (const char *cursor = text; *cursor != '\0'; cursor++) {
        if (!islower((unsigned char)*cursor) && *cursor != '_') {
            return false;
        }
    }
    return true;
}

const char *lex_find_value(const ParsedLine *line, const char *key) {
    for (int index = 0; index < line->pair_count; index++) {
        if (strcmp(line->pairs[index].key, key) == 0) {
            return line->pairs[index].value;
        }
    }
    return NULL;
}

bool lex_exact_keys(const ParsedLine *line, const char *const *keys, int key_count) {
    if (line->pair_count != key_count) {
        return false;
    }
    for (int index = 0; index < line->pair_count; index++) {
        bool found = false;
        for (int k = 0; k < key_count; k++) {
            if (strcmp(line->pairs[index].key, keys[k]) == 0) {
                found = true;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

bool lex_subset_keys(const ParsedLine *line, const char *const *keys, int key_count) {
    for (int index = 0; index < line->pair_count; index++) {
        bool found = false;
        for (int k = 0; k < key_count; k++) {
            if (strcmp(line->pairs[index].key, keys[k]) == 0) {
                found = true;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

StatusCode lex_parse_line(const char *line, ParsedLine *out) {
    char buffer[MAX_LINE];
    memset(out, 0, sizeof(*out));
    strncpy(buffer, line, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';
    char *word = strtok(buffer, " \t\r\n");
    if (word == NULL) {
        return ST_OK;
    }
    strncpy(out->command, word, MAX_ID - 1);
    for (char *ch = out->command; *ch != '\0'; ch++) {
        *ch = (char)toupper((unsigned char)*ch);
    }
    word = strtok(NULL, " \t\r\n");
    while (word != NULL) {
        if (out->pair_count >= MAX_PAIRS) {
            return ST_BAD_ARG;
        }
        char *equals = strchr(word, '=');
        if (equals == NULL || equals == word || equals[1] == '\0' || strchr(equals + 1, '=') != NULL) {
            return ST_BAD_ARG;
        }
        *equals = '\0';
        if (!lex_valid_key(word) || strlen(equals + 1) >= MAX_WORD ||
            lex_find_value(out, word) != NULL) {
            return ST_BAD_ARG;
        }
        Pair *pair = &out->pairs[out->pair_count++];
        strncpy(pair->key, word, MAX_ID - 1);
        strncpy(pair->value, equals + 1, MAX_WORD - 1);
        word = strtok(NULL, " \t\r\n");
    }
    return ST_OK;
}
