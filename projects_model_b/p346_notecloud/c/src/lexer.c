#include "common.h"

const Param *lex_find(const Params *params, const char *key) {
    int i;
    for (i = 0; i < params->count; i++) {
        if (strcmp(params->items[i].key, key) == 0) {
            return &params->items[i];
        }
    }
    return NULL;
}

bool lex_has(const Params *params, const char *key) {
    return lex_find(params, key) != NULL;
}

int lex_reject_unknown(const Params *params, const char *const *allowed,
                       int allowed_count, char *err) {
    int i;
    int j;
    for (i = 0; i < params->count; i++) {
        bool known = false;
        for (j = 0; j < allowed_count; j++) {
            if (strcmp(params->items[i].key, allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            strcpy(err, "ARGS");
            return -1;
        }
    }
    return 0;
}

static bool lex_word_ok(const char *text, size_t len) {
    size_t i;
    if (len == 0) {
        return false;
    }
    for (i = 0; i < len; i++) {
        if (!isalpha((unsigned char)text[i])) {
            return false;
        }
    }
    return true;
}

int lex_tokenize(const char *line, char *cmd, size_t cmd_size, Params *params,
                 char *err) {
    const char *cursor = line;
    size_t len;
    int token_count = 0;
    int i;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor++;
    }
    len = 0;
    while (cursor[len] != '\0' && !isspace((unsigned char)cursor[len])) {
        len++;
    }
    if (!lex_word_ok(cursor, len) || len + 1 > cmd_size) {
        strcpy(err, "SYNTAX");
        return -1;
    }
    for (i = 0; i < (int)len; i++) {
        cmd[i] = (char)toupper((unsigned char)cursor[i]);
    }
    cmd[len] = '\0';
    cursor += len;
    params->count = 0;
    token_count = 0;
    while (true) {
        const char *start;
        size_t span;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        span = 0;
        while (start[span] != '\0' && !isspace((unsigned char)start[span])) {
            span++;
        }
        token_count++;
        if (token_count > NC_MAX_PARAMS) {
            strcpy(err, "ARGS");
            return -1;
        }
        {
            const char *eq = memchr(start, '=', span);
            size_t key_len;
            size_t value_len;
            if (eq == NULL || memchr(eq + 1, '=', span - (size_t)(eq - start) - 1) != NULL) {
                strcpy(err, "SYNTAX");
                return -1;
            }
            key_len = (size_t)(eq - start);
            value_len = span - key_len - 1;
            if (key_len == 0 || value_len == 0 || key_len + 1 > NC_KEY_MAX ||
                value_len + 1 > NC_VALUE_MAX) {
                strcpy(err, value_len + 1 > NC_VALUE_MAX ? "VALUE" : "SYNTAX");
                return -1;
            }
            for (i = 0; i < (int)key_len; i++) {
                params->items[params->count].key[i] =
                    (char)tolower((unsigned char)start[i]);
            }
            params->items[params->count].key[key_len] = '\0';
            memcpy(params->items[params->count].value, eq + 1, value_len);
            params->items[params->count].value[value_len] = '\0';
            for (i = 0; i < params->count; i++) {
                if (strcmp(params->items[i].key,
                           params->items[params->count].key) == 0) {
                    strcpy(err, "ARGS");
                    return -1;
                }
            }
            params->count++;
        }
        cursor = start + span;
    }
    return 0;
}

int lex_decode_int(const char *text, int64_t *value, char *err) {
    size_t i = 0;
    bool negative = false;
    uint64_t total = 0;
    if (text[0] == '-') {
        negative = true;
        i = 1;
    }
    if (text[i] == '\0') {
        strcpy(err, "VALUE");
        return -1;
    }
    for (; text[i] != '\0'; i++) {
        uint64_t digit;
        if (text[i] < '0' || text[i] > '9') {
            strcpy(err, "VALUE");
            return -1;
        }
        digit = (uint64_t)(text[i] - '0');
        if (total > ((uint64_t)INT64_MAX - digit) / 10u) {
            strcpy(err, "VALUE");
            return -1;
        }
        total = total * 10u + digit;
    }
    *value = negative ? -(int64_t)total : (int64_t)total;
    return 0;
}

int lex_int_param(const Params *params, const char *key,
                  const char *const *allowed, int allowed_count,
                  bool required, int64_t fallback, int64_t *value, char *err) {
    const Param *found;
    if (lex_reject_unknown(params, allowed, allowed_count, err) != 0) {
        return -1;
    }
    found = lex_find(params, key);
    if (found == NULL) {
        if (required) {
            strcpy(err, "ARGS");
            return -1;
        }
        *value = fallback;
        return 0;
    }
    return lex_decode_int(found->value, value, err);
}
