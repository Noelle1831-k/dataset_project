#include "common.h"

bool lex_line(const char *line, Parsed *parsed) {
    memset(parsed, 0, sizeof(*parsed));
    parsed->blank = true;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        size_t token_len = (size_t)(cursor - start);
        if (parsed->blank) {
            parsed->blank = false;
            size_t verb_len = token_len < sizeof(parsed->verb) - 1 ? token_len : sizeof(parsed->verb) - 1;
            for (size_t i = 0; i < verb_len; i++) {
                parsed->verb[i] = (char)toupper((unsigned char)start[i]);
            }
            continue;
        }
        const char *equals = (const char *)memchr(start, '=', token_len);
        if (equals == NULL) {
            snprintf(parsed->error, sizeof(parsed->error), "SYNTAX");
            return false;
        }
        size_t key_len = (size_t)(equals - start);
        size_t value_len = token_len - key_len - 1;
        if (key_len == 0 || value_len == 0) {
            snprintf(parsed->error, sizeof(parsed->error), "ARG_MISSING");
            return false;
        }
        if (token_len > MAX_TOKEN_LEN) {
            snprintf(parsed->error, sizeof(parsed->error), "ARG_TOO_LONG");
            return false;
        }
        char key[MAX_TOKEN_LEN + 1];
        char value[MAX_TOKEN_LEN + 1];
        snprintf(key, sizeof(key), "%.*s", (int)key_len, start);
        snprintf(value, sizeof(value), "%.*s", (int)value_len, equals + 1);
        if (args_has(&parsed->args, key)) {
            snprintf(parsed->error, sizeof(parsed->error), "ARG_DUPLICATE");
            return false;
        }
        if (parsed->args.count >= MAX_ARGS) {
            snprintf(parsed->error, sizeof(parsed->error), "ARG_LIMIT");
            return false;
        }
        Arg *slot = &parsed->args.items[parsed->args.count++];
        memcpy(slot->key, key, sizeof(slot->key));
        memcpy(slot->value, value, sizeof(slot->value));
    }
    return parsed->error[0] == '\0';
}

const char *args_get(const Args *args, const char *key) {
    for (int i = 0; i < args->count; i++) {
        if (strcmp(args->items[i].key, key) == 0) {
            return args->items[i].value;
        }
    }
    return NULL;
}

bool args_has(const Args *args, const char *key) {
    return args_get(args, key) != NULL;
}

const char *require_keys(const Args *args, const char *const *required, int required_count,
                         const char *const *optional, int optional_count) {
    for (int i = 0; i < args->count; i++) {
        bool allowed = false;
        for (int j = 0; j < required_count; j++) {
            if (strcmp(args->items[i].key, required[j]) == 0) {
                allowed = true;
            }
        }
        for (int j = 0; j < optional_count; j++) {
            if (strcmp(args->items[i].key, optional[j]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return "ARG_UNKNOWN";
        }
    }
    for (int j = 0; j < required_count; j++) {
        if (!args_has(args, required[j])) {
            return "ARG_MISSING";
        }
    }
    return NULL;
}

bool parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    const char *cursor = text;
    bool negative = false;
    if (*cursor == '+' || *cursor == '-') {
        negative = *cursor == '-';
        cursor++;
    }
    if (*cursor == '\0') {
        return false;
    }
    int64_t value = 0;
    for (; *cursor != '\0'; cursor++) {
        if (!isdigit((unsigned char)*cursor)) {
            return false;
        }
        if (value <= 1000000000000000LL) {
            value = value * 10 + (*cursor - '0');
        }
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool parse_word(const char *text, size_t max_len, char *out, size_t out_size) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    size_t len = strlen(text);
    if (len > max_len || len + 1 > out_size) {
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        if (!isalnum((unsigned char)text[i]) && text[i] != '_' && text[i] != '-') {
            return false;
        }
    }
    memcpy(out, text, len + 1);
    return true;
}
