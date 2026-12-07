#include "common.h"

int lex_tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    int length = 0;
    size_t index = 0;
    char current[MAX_TOKEN];

    while (line[index] != '\0') {
        const char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
            ch == '\v' || ch == '\f') {
            if (length > 0) {
                if (count >= max_tokens) {
                    return -1;
                }
                current[length] = '\0';
                strncpy(tokens[count], current, MAX_TOKEN - 1);
                tokens[count][MAX_TOKEN - 1] = '\0';
                count += 1;
                length = 0;
            }
        } else {
            if (length >= MAX_TOKEN - 1) {
                return -1;
            }
            current[length] = ch;
            length += 1;
        }
        index += 1;
    }
    if (length > 0) {
        if (count >= max_tokens) {
            return -1;
        }
        current[length] = '\0';
        strncpy(tokens[count], current, MAX_TOKEN - 1);
        tokens[count][MAX_TOKEN - 1] = '\0';
        count += 1;
    }
    return count;
}

const char *lex_get(const Fields *fields, const char *key) {
    int index = 0;
    for (; index < fields->count; ++index) {
        if (strcmp(fields->items[index].key, key) == 0) {
            return fields->items[index].value;
        }
    }
    return NULL;
}

bool lex_has(const Fields *fields, const char *key) {
    return lex_get(fields, key) != NULL;
}

bool lex_only(const Fields *fields, const char *const *allowed, int count) {
    int index = 0;
    for (; index < fields->count; ++index) {
        int probe = 0;
        bool known = false;
        for (; probe < count; ++probe) {
            if (strcmp(fields->items[index].key, allowed[probe]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return false;
        }
    }
    return true;
}

bool lex_decode(char tokens[][MAX_TOKEN], int count, Fields *out) {
    int index = 0;
    out->count = 0;
    for (; index < count; ++index) {
        const char *token = tokens[index];
        const char *at = strchr(token, '=');
        int probe = 0;
        if (at == NULL || at == token || at[1] == '\0') {
            return false;
        }
        if (out->count >= MAX_FIELDS) {
            return false;
        }
        for (; probe < out->count; ++probe) {
            if (strncmp(out->items[probe].key, token,
                        (size_t)(at - token)) == 0 &&
                strlen(out->items[probe].key) == (size_t)(at - token)) {
                return false;
            }
        }
        strncpy(out->items[out->count].key, token, (size_t)(at - token));
        out->items[out->count].key[at - token] = '\0';
        strncpy(out->items[out->count].value, at + 1, MAX_TOKEN - 1);
        out->items[out->count].value[MAX_TOKEN - 1] = '\0';
        if (strlen(at + 1) >= MAX_TOKEN - 1) {
            return false;
        }
        out->count += 1;
    }
    return true;
}

bool lex_is_identifier(const char *value) {
    const size_t length = strlen(value);
    size_t index = 0;
    if (length < 2 || length > 20) {
        return false;
    }
    for (; index < length; ++index) {
        const char ch = value[index];
        const bool lower = ch >= 'a' && ch <= 'z';
        const bool upper = ch >= 'A' && ch <= 'Z';
        const bool digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool lex_parse_i64(const char *text, int64_t *out) {
    size_t cursor = 0;
    bool negative = false;
    int64_t magnitude = 0;
    const size_t length = strlen(text);

    if (length == 0) {
        return false;
    }
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        cursor = 1;
    }
    if (cursor >= length) {
        return false;
    }
    for (; cursor < length; ++cursor) {
        const char ch = text[cursor];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (magnitude > (INT64_MAX - (int64_t)(ch - '0')) / 10) {
            return false;
        }
        magnitude = magnitude * 10 + (int64_t)(ch - '0');
    }
    *out = negative ? -magnitude : magnitude;
    return true;
}

bool lex_bounded(const char *text, int64_t low, int64_t high, int64_t *out) {
    int64_t value = 0;
    if (!lex_parse_i64(text, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

void lex_upper(char *text) {
    size_t index = 0;
    for (; text[index] != '\0'; ++index) {
        if (text[index] >= 'a' && text[index] <= 'z') {
            text[index] = (char)(text[index] - 'a' + 'A');
        }
    }
}

void lex_lower(char *text) {
    size_t index = 0;
    for (; text[index] != '\0'; ++index) {
        if (text[index] >= 'A' && text[index] <= 'Z') {
            text[index] = (char)(text[index] - 'A' + 'a');
        }
    }
}
