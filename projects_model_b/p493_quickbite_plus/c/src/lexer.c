#include "common.h"

int lex_blank(const char *raw) {
    if (raw == NULL) {
        return 1;
    }
    for (const char *cursor = raw; *cursor != '\0'; ++cursor) {
        if (!isspace((unsigned char)*cursor)) {
            return 0;
        }
    }
    return 1;
}

int lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || *text == '\0' || out == NULL) {
        return 0;
    }
    const char *cursor = text;
    int64_t sign = 1;
    if (*cursor == '-') {
        sign = -1;
        ++cursor;
    }
    if (*cursor == '\0') {
        return 0;
    }
    size_t digits = 0;
    int64_t value = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9' || digits >= 15) {
            return 0;
        }
        value = value * 10 + (*cursor - '0');
        ++digits;
        ++cursor;
    }
    value *= sign;
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

int lex_decode_token(const char *text, int low, int high, char *out, size_t cap) {
    if (text == NULL || out == NULL) {
        return 0;
    }
    const int length = (int)strlen(text);
    if (length < low || length > high || (size_t)length + 1 > cap) {
        return 0;
    }
    for (int index = 0; index < length; ++index) {
        char ch = text[index];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch - 'A' + 'a');
        }
        const bool legal = (ch >= 'a' && ch <= 'z') || ch == '_' || ch == '-' ||
                           (ch >= '0' && ch <= '9');
        if (!legal || (index == 0 && !(ch >= 'a' && ch <= 'z'))) {
            return 0;
        }
        out[index] = ch;
    }
    out[length] = '\0';
    return 1;
}

static int decode_key(const char *text, char *out, size_t cap) {
    const size_t length = strlen(text);
    if (length == 0 || length > 24 || length + 1 > cap) {
        return 0;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = text[index];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch - 'A' + 'a');
        }
        if (!((ch >= 'a' && ch <= 'z') || ch == '_') ||
            (index == 0 && !(ch >= 'a' && ch <= 'z'))) {
            return 0;
        }
        out[index] = ch;
    }
    out[length] = '\0';
    return 1;
}

int lex_parse_line(const char *raw, char *command, size_t cap, Pair *pairs, int *pair_count) {
    if (raw == NULL || command == NULL || pairs == NULL || pair_count == NULL) {
        return 0;
    }
    const size_t raw_length = strlen(raw);
    if (raw_length > 512) {
        return 0;
    }
    char copy[513];
    memcpy(copy, raw, raw_length + 1);
    *pair_count = 0;
    char *token = strtok(copy, " \t\r\n\v\f");
    if (token == NULL || strlen(token) + 1 > cap) {
        return 0;
    }
    size_t index = 0;
    for (; token[index] != '\0'; ++index) {
        char ch = token[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        if (!((ch >= 'A' && ch <= 'Z') || ch == '_')) {
            return 0;
        }
        command[index] = ch;
    }
    command[index] = '\0';
    int used = 0;
    while ((token = strtok(NULL, " \t\r\n\v\f")) != NULL) {
        if (used >= 15) {
            return 0;
        }
        char *marker = strchr(token, '=');
        if (marker == NULL || strchr(marker + 1, '=') != NULL || marker[1] == '\0') {
            return 0;
        }
        *marker = '\0';
        const char *value = marker + 1;
        if (strlen(value) + 1 > PAIR_VALUE_CAP) {
            return 0;
        }
        char key[PAIR_KEY_CAP];
        if (!decode_key(token, key, sizeof(key))) {
            return 0;
        }
        for (int prior = 0; prior < used; ++prior) {
            if (strcmp(pairs[prior].key, key) == 0) {
                return 0;
            }
        }
        strcpy(pairs[used].key, key);
        strcpy(pairs[used].value, value);
        ++used;
    }
    *pair_count = used;
    return 1;
}

int lex_only_keys(const Pair *pairs, int count, const char *const *allowed, int allowed_count) {
    for (int index = 0; index < count; ++index) {
        bool found = false;
        for (int candidate = 0; candidate < allowed_count; ++candidate) {
            if (strcmp(pairs[index].key, allowed[candidate]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return 0;
        }
    }
    return 1;
}

int lex_require_keys(const Pair *pairs, int count, const char *const *required, int required_count) {
    for (int index = 0; index < required_count; ++index) {
        bool found = false;
        for (int candidate = 0; candidate < count; ++candidate) {
            if (strcmp(pairs[candidate].key, required[index]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return 0;
        }
    }
    return 1;
}
