#include "common.h"

static const char *g_error = "SYNTAX";

void err_set(const char *code) {
    g_error = code;
}

const char *err_get(void) {
    return g_error;
}

void err_clear(void) {
    g_error = "SYNTAX";
}

int lex_tokenize(char *line, char **tokens, int cap) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < cap) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

StatusCode lex_pairs(char **tokens, int ntok, PairSet *set) {
    set->count = 0;
    for (int index = 0; index < ntok; index++) {
        char *token = tokens[index];
        char *eq = strchr(token, '=');
        if (eq == NULL || eq == token || eq[1] == '\0') {
            err_set("SYNTAX");
            return ST_BAD_ARG;
        }
        *eq = '\0';
        if (set->count >= MAX_PAIRS) {
            err_set("SYNTAX");
            return ST_BAD_ARG;
        }
        for (int probe = 0; probe < set->count; probe++) {
            if (strcmp(set->items[probe].key, token) == 0) {
                err_set("SYNTAX");
                return ST_BAD_ARG;
            }
        }
        set->items[set->count].key = token;
        set->items[set->count].value = eq + 1;
        set->count++;
    }
    return ST_OK;
}

const char *lex_value(const PairSet *set, const char *key) {
    for (int index = 0; index < set->count; index++) {
        if (strcmp(set->items[index].key, key) == 0) {
            return set->items[index].value;
        }
    }
    return NULL;
}

bool lex_has(const PairSet *set, const char *key) {
    return lex_value(set, key) != NULL;
}

StatusCode lex_require(const PairSet *set, const char *const *keys, int count) {
    for (int index = 0; index < count; index++) {
        if (!lex_has(set, keys[index])) {
            err_set("ARG_COUNT");
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_reject(const PairSet *set, const char *const *allowed, int count) {
    for (int index = 0; index < set->count; index++) {
        bool known = false;
        for (int probe = 0; probe < count; probe++) {
            if (strcmp(set->items[index].key, allowed[probe]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            err_set("SYNTAX");
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_int(const char *text, int64_t lo, int64_t hi, const char *code,
                   int64_t *out) {
    const int64_t cap = 1000000000000000000LL;
    size_t pos = 0;
    bool negative = false;
    int64_t value = 0;
    if (text[pos] == '+' || text[pos] == '-') {
        negative = text[pos] == '-';
        pos++;
    }
    if (text[pos] == '\0') {
        err_set(code);
        return ST_BAD_ARG;
    }
    for (; text[pos] != '\0'; pos++) {
        if (!isdigit((unsigned char)text[pos])) {
            err_set(code);
            return ST_BAD_ARG;
        }
        int64_t digit = (int64_t)(text[pos] - '0');
        if (value > (cap - digit) / 10) {
            value = cap;
        } else {
            value = value * 10 + digit;
        }
    }
    if (negative) {
        value = -value;
    }
    if (value < lo || value > hi) {
        err_set(code);
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_check_id(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > ID_MAX) {
        err_set("BAD_ID");
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            err_set("BAD_ID");
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
