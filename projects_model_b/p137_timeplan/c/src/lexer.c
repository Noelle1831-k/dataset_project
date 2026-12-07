#include "common.h"

int lex_split(const char *line, char tokens[][MAX_TOKEN + 1], int max_tokens) {
    int count = 0;
    const char *cursor = line;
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
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length >= MAX_TOKEN) {
                return -1;
            }
            tokens[count][length++] = *cursor++;
        }
        tokens[count][length] = '\0';
        count++;
    }
    return count;
}

int lex_name(const char *value, int limit) {
    if (value == NULL) {
        return 0;
    }
    int length = (int)strlen(value);
    if (length == 0 || length > limit) {
        return 0;
    }
    for (int index = 0; index < length; index++) {
        char ch = value[index];
        bool name = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                    (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!name) {
            return 0;
        }
    }
    return 1;
}

int lex_parse_fields(char tokens[][MAX_TOKEN + 1], int count, Fields *fields) {
    fields->count = 0;
    for (int index = 0; index < count; index++) {
        char *token = tokens[index];
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            return 0;
        }
        size_t key_len = (size_t)(equals - token);
        size_t value_len = strlen(equals + 1);
        if (key_len >= MAX_KEY || value_len > MAX_TOKEN || fields->count >= MAX_FIELDS) {
            return 0;
        }
        char key[MAX_KEY];
        memcpy(key, token, key_len);
        key[key_len] = '\0';
        if (lex_has(fields, key)) {
            return 0;
        }
        strcpy(fields->keys[fields->count], key);
        strcpy(fields->vals[fields->count], equals + 1);
        fields->count++;
    }
    return 1;
}

int lex_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    if (raw == NULL) {
        return 0;
    }
    size_t length = strlen(raw);
    if (length == 0 || length > 12) {
        return 0;
    }
    size_t first = (raw[0] == '-') ? 1 : 0;
    if (first == length) {
        return 0;
    }
    for (size_t index = first; index < length; index++) {
        if (raw[index] < '0' || raw[index] > '9') {
            return 0;
        }
    }
    int64_t value = strtoll(raw, NULL, 10);
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

int lex_has(const Fields *fields, const char *key) {
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->keys[index], key) == 0) {
            return 1;
        }
    }
    return 0;
}

const char *lex_get(const Fields *fields, const char *key) {
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->keys[index], key) == 0) {
            return fields->vals[index];
        }
    }
    return NULL;
}

int lex_require(const Fields *fields, const char *const *names, int count) {
    for (int index = 0; index < count; index++) {
        if (!lex_has(fields, names[index])) {
            return 0;
        }
    }
    return 1;
}

int lex_unknown(const Fields *fields, const char *const *allowed, int count) {
    for (int index = 0; index < fields->count; index++) {
        int found = 0;
        for (int name = 0; name < count; name++) {
            if (strcmp(fields->keys[index], allowed[name]) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            return 1;
        }
    }
    return 0;
}
