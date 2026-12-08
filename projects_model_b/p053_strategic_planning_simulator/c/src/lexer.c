#include "common.h"

const char *lex_status_code(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_RANGE: return "RANGE";
        case ST_UNKNOWN: return "UNKNOWN";
        case ST_STATE: return "STATE";
        case ST_CONFLICT: return "CONFLICT";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_BUDGET: return "BUDGET";
        case ST_UNDO: return "UNDO";
        default: return "SYNTAX";
    }
}

StatusCode lex_parse_line(const char *raw, char *command, size_t command_cap,
                          char tokens[][LEX_TOKEN_CAP], int *token_count) {
    char buffer[1024];
    if (strlen(raw) >= sizeof(buffer)) {
        return ST_SYNTAX;
    }
    strcpy(buffer, raw);
    char *cursor = buffer;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor++;
    }
    if (*cursor == '\0') {
        return ST_EMPTY;
    }
    char *item = strtok(cursor, " \t\r\n\v\f");
    int count = 0;
    while (item != NULL && count < LEX_MAX_ARGS + 1) {
        if (count == 0) {
            if (strlen(item) >= command_cap) {
                return ST_SYNTAX;
            }
            size_t index;
            for (index = 0; item[index] != '\0'; index++) {
                if (!isalpha((unsigned char)item[index])) {
                    return ST_SYNTAX;
                }
                command[index] = (char)toupper((unsigned char)item[index]);
            }
            command[index] = '\0';
        } else {
            if (strlen(item) >= LEX_TOKEN_CAP) {
                return ST_SYNTAX;
            }
            strcpy(tokens[count - 1], item);
        }
        count++;
        item = strtok(NULL, " \t\r\n\v\f");
    }
    if (item != NULL) {
        return ST_SYNTAX;
    }
    *token_count = count - 1;
    return count > 0 ? ST_OK : ST_EMPTY;
}

StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    size_t length = strlen(text);
    if (length == 0 || length > 12) {
        return ST_BAD_ARG;
    }
    size_t index = 0;
    int64_t sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        index = 1;
    }
    if (index == length) {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    for (; index < length; index++) {
        if (!isdigit((unsigned char)text[index])) {
            return ST_BAD_ARG;
        }
        value = value * 10 + (text[index] - '0');
    }
    value *= sign;
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_parse_args(char tokens[][LEX_TOKEN_CAP], int token_count,
                          const char *const *allowed, int allowed_count, ArgList *out) {
    out->count = 0;
    int index;
    for (index = 0; index < token_count; index++) {
        char *equals = strchr(tokens[index], '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        if (equals == tokens[index] || equals[1] == '\0') {
            return ST_BAD_ARG;
        }
        char *key = tokens[index];
        char *value = equals + 1;
        size_t key_len = (size_t)(equals - tokens[index]);
        size_t value_len = strlen(value);
        if (key_len >= sizeof(out->items[0].key) || value_len >= sizeof(out->items[0].value)) {
            return ST_BAD_ARG;
        }
        size_t pos;
        for (pos = 0; pos < key_len; pos++) {
            if (isalpha((unsigned char)key[pos]) && !islower((unsigned char)key[pos])) {
                return ST_BAD_ARG;
            }
        }
        bool known = false;
        for (pos = 0; pos < (size_t)allowed_count; pos++) {
            if (strlen(allowed[pos]) == key_len &&
                strncmp(key, allowed[pos], key_len) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
        for (pos = 0; pos < (size_t)out->count; pos++) {
            if (strncmp(out->items[pos].key, key, key_len) == 0 &&
                out->items[pos].key[key_len] == '\0') {
                return ST_BAD_ARG;
            }
        }
        KeyValue *slot = &out->items[out->count];
        memcpy(slot->key, key, key_len);
        slot->key[key_len] = '\0';
        memcpy(slot->value, value, value_len + 1);
        out->count++;
    }
    return ST_OK;
}

const char *lex_get(const ArgList *args, const char *key) {
    int index;
    for (index = 0; index < args->count; index++) {
        if (strcmp(args->items[index].key, key) == 0) {
            return args->items[index].value;
        }
    }
    return NULL;
}

bool lex_has(const ArgList *args, const char *key) {
    return lex_get(args, key) != NULL;
}

bool lex_required(const ArgList *args, const char *const *keys, int key_count) {
    if (args->count != key_count) {
        return false;
    }
    int index;
    for (index = 0; index < key_count; index++) {
        if (!lex_has(args, keys[index])) {
            return false;
        }
    }
    return true;
}
