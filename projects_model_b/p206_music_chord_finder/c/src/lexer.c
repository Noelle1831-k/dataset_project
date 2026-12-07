#include "common.h"

static bool lex_copy_token(char *dest, size_t cap, const char *src) {
    size_t length = strlen(src);
    if (length == 0 || length >= cap) {
        return false;
    }
    memcpy(dest, src, length + 1);
    return true;
}

ParsedLine lex_decode(const char *raw) {
    ParsedLine out;
    memset(&out, 0, sizeof out);
    if (strlen(raw) >= LINE_BUF) {
        out.is_empty = false;
        out.valid = false;
        return out;
    }
    char copy[LINE_BUF];
    memcpy(copy, raw, strlen(raw) + 1);
    char *token = strtok(copy, " \t\r\n\v\f");
    if (token == NULL) {
        out.is_empty = true;
        out.valid = true;
        return out;
    }
    if (strchr(token, '=') != NULL
        || !lex_copy_token(out.command, sizeof out.command, token)) {
        out.valid = false;
        return out;
    }
    for (size_t i = 0; out.command[i] != '\0'; ++i) {
        out.command[i] = (char)toupper((unsigned char)out.command[i]);
    }
    while ((token = strtok(NULL, " \t\r\n\v\f")) != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0'
            || out.args.count >= MAX_ARGS) {
            out.valid = false;
            return out;
        }
        size_t key_len = (size_t)(equals - token);
        size_t value_len = strlen(equals + 1);
        if (key_len >= sizeof out.args.items[0].key
            || value_len >= sizeof out.args.items[0].value) {
            out.valid = false;
            return out;
        }
        KeyValue *slot = &out.args.items[out.args.count];
        memcpy(slot->key, token, key_len);
        slot->key[key_len] = '\0';
        memcpy(slot->value, equals + 1, value_len + 1);
        if (lex_has(&out.args, slot->key)) {
            out.valid = false;
            return out;
        }
        out.args.count += 1;
    }
    out.valid = true;
    return out;
}

bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    size_t pos = 0;
    int sign = 1;
    if (text[pos] == '+' || text[pos] == '-') {
        if (text[pos] == '-') {
            sign = -1;
        }
        pos += 1;
    }
    if (text[pos] == '\0') {
        return false;
    }
    int64_t value = 0;
    for (; text[pos] != '\0'; ++pos) {
        if (!isdigit((unsigned char)text[pos])) {
            return false;
        }
        value = value * 10 + (text[pos] - '0');
        if (value > high + 1) {
            return false;
        }
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

const char *lex_get(const ArgList *args, const char *key) {
    for (int i = 0; i < args->count; ++i) {
        if (strcmp(args->items[i].key, key) == 0) {
            return args->items[i].value;
        }
    }
    return NULL;
}

bool lex_has(const ArgList *args, const char *key) {
    return lex_get(args, key) != NULL;
}
