#include "common.h"

bool lex_split(const char *line, Tokens *tokens) {
    int index = 0;
    tokens->count = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) index++;
        if (line[index] == '\0') break;
        if (tokens->count >= MAX_TOKENS) return false;
        size_t length = 0;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            if (length + 1 >= TOKEN_LEN) return false;
            tokens->items[tokens->count].text[length++] = line[index++];
        }
        tokens->items[tokens->count].text[length] = '\0';
        tokens->count++;
    }
    return true;
}

bool lex_parse(const Tokens *tokens, Fields *fields) {
    fields->count = 0;
    for (int index = 1; index < tokens->count; index++) {
        const char *token = tokens->items[index].text;
        const char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') return false;
        size_t key_length = (size_t)(equals - token);
        size_t value_length = strlen(equals + 1);
        if (key_length >= sizeof(fields->items[0].key)) return false;
        if (value_length >= sizeof(fields->items[0].value)) return false;
        if (fields->count >= MAX_FIELDS) return false;
        for (int prior = 0; prior < fields->count; prior++) {
            if (strlen(fields->items[prior].key) == key_length &&
                strncmp(fields->items[prior].key, token, key_length) == 0) return false;
        }
        Field *slot = &fields->items[fields->count];
        memcpy(slot->key, token, key_length);
        slot->key[key_length] = '\0';
        strcpy(slot->value, equals + 1);
        fields->count++;
    }
    return true;
}

bool lex_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    int index = 0;
    bool negative = false;
    int64_t value = 0;
    if (text == NULL || text[0] == '\0') return false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (text[index] == '\0') return false;
    for (; text[index] != '\0'; index++) {
        if (!isdigit((unsigned char)text[index])) return false;
        int digit = text[index] - '0';
        if (value > (INT64_MAX - digit) / 10) return false;
        value = value * 10 + digit;
    }
    if (negative) value = -value;
    if (value < low || value > high) return false;
    *out = value;
    return true;
}

bool lex_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 12) return false;
    if (!isalpha((unsigned char)text[0])) return false;
    for (size_t index = 0; index < length; index++) {
        unsigned char byte = (unsigned char)text[index];
        if (!isalnum(byte) && byte != '_') return false;
    }
    return true;
}

const char *lex_field(const Fields *fields, const char *key) {
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->items[index].key, key) == 0) return fields->items[index].value;
    }
    return NULL;
}

bool lex_keys(const Fields *fields, const char *const required[], int required_count,
              const char *const optional[], int optional_count) {
    for (int index = 0; index < required_count; index++) {
        if (lex_field(fields, required[index]) == NULL) return false;
    }
    for (int index = 0; index < fields->count; index++) {
        bool allowed = false;
        for (int r = 0; r < required_count; r++) {
            if (strcmp(fields->items[index].key, required[r]) == 0) allowed = true;
        }
        for (int o = 0; o < optional_count; o++) {
            if (strcmp(fields->items[index].key, optional[o]) == 0) allowed = true;
        }
        if (!allowed) return false;
    }
    return true;
}
