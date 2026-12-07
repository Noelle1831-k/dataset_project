#include "common.h"

void lex_print_error(const char *code) {
    printf("ERR %s\n", code);
}

bool lex_decode_int(const char *text, int64_t *out) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    const char *cursor = text;
    bool negative = false;
    if (*cursor == '-') {
        negative = true;
        cursor++;
    }
    if (*cursor == '\0') {
        return false;
    }
    const char *scan = cursor;
    while (*scan != '\0') {
        if (*scan < '0' || *scan > '9') {
            return false;
        }
        scan++;
    }
    int64_t value = 0;
    while (*cursor != '\0') {
        value = value * 10 + (int64_t)(*cursor - '0');
        if (value > 1000000) {
            value = 1000000;
            break;
        }
        cursor++;
    }
    *out = negative ? -value : value;
    return true;
}

bool lex_valid_id(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > ID_MAX) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        char symbol = text[index];
        bool letter = (symbol >= 'a' && symbol <= 'z') || (symbol >= 'A' && symbol <= 'Z');
        bool digit = symbol >= '0' && symbol <= '9';
        if (!letter && !digit && symbol != '_') {
            return false;
        }
    }
    return true;
}

const char *lex_arg(const LexResult *args, const char *key) {
    for (int index = 0; index < args->argc; index++) {
        if (strcmp(args->args[index].key, key) == 0) {
            return args->args[index].value;
        }
    }
    return NULL;
}

bool lex_reject_unknown(const LexResult *args, const char *const *allowed, int allowed_count) {
    for (int index = 0; index < args->argc; index++) {
        bool known = false;
        for (int slot = 0; slot < allowed_count; slot++) {
            if (strcmp(args->args[index].key, allowed[slot]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return true;
        }
    }
    return false;
}

const char *lex_missing(const LexResult *args, const char *const *keys, int key_count) {
    for (int index = 0; index < key_count; index++) {
        if (lex_arg(args, keys[index]) == NULL) {
            return keys[index];
        }
    }
    return NULL;
}

void lex_line(const char *line, LexResult *out) {
    memset(out, 0, sizeof(*out));
    const char *cursor = line;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor++;
    }
    if (*cursor == '\0') {
        return;
    }
    size_t cmd_len = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (cmd_len + 1 >= CMD_MAX) {
            out->bad = true;
            return;
        }
        out->cmd[cmd_len++] = (char)toupper((unsigned char)*cursor);
        cursor++;
    }
    out->cmd[cmd_len] = '\0';
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        char token[KEY_MAX + VALUE_MAX];
        size_t token_len = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (token_len + 1 >= sizeof(token)) {
                out->bad = true;
                return;
            }
            token[token_len++] = *cursor++;
        }
        token[token_len] = '\0';
        char *equals = strchr(token, '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL
                || equals == token || equals[1] == '\0') {
            out->bad = true;
            return;
        }
        size_t key_len = (size_t)(equals - token);
        if (key_len >= KEY_MAX) {
            out->bad = true;
            return;
        }
        char key[KEY_MAX];
        for (size_t index = 0; index < key_len; index++) {
            key[index] = (char)tolower((unsigned char)token[index]);
        }
        key[key_len] = '\0';
        if (lex_arg(out, key) != NULL || out->argc >= MAX_ARGS) {
            out->bad = true;
            return;
        }
        if (strlen(equals + 1) >= VALUE_MAX) {
            out->bad = true;
            return;
        }
        Arg *slot = &out->args[out->argc];
        strcpy(slot->key, key);
        strcpy(slot->value, equals + 1);
        out->argc++;
    }
}
