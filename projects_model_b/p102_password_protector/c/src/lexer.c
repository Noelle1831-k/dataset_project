#include "common.h"

StatusCode g_status = ST_OK;
const char *g_error_code = "";

void err_clear(void) {
    g_status = ST_OK;
    g_error_code = "";
}

void err_set(StatusCode status, const char *code) {
    g_status = status;
    g_error_code = code;
}

bool err_ok(void) {
    return g_status == ST_OK;
}

bool lex_is_int_text(const char *text) {
    size_t index = 0;
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    if (text[0] == '-') {
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    for (; text[index] != '\0'; ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    return true;
}

bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    char *end = NULL;
    long long value = 0;
    if (!lex_is_int_text(text)) {
        err_set(ST_TYPE, "TYPE");
        return false;
    }
    errno = 0;
    value = strtoll(text, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0' || value < low ||
        value > high) {
        err_set(ST_RANGE, "RANGE");
        return false;
    }
    *out = (int64_t)value;
    return true;
}

static bool lex_key_ok(const char *key) {
    size_t index = 0;
    if (key[0] < 'a' || key[0] > 'z') {
        return false;
    }
    for (; key[index] != '\0'; ++index) {
        bool letter = key[index] >= 'a' && key[index] <= 'z';
        bool digit = key[index] >= '0' && key[index] <= '9';
        if (!letter && !digit && key[index] != '_') {
            return false;
        }
    }
    return true;
}

bool lex_parse_line(const char *line, LexParsed *parsed) {
    const char *cursor = line;
    size_t length = 0;
    bool first = true;
    parsed->count = 0;
    while (*cursor != '\0') {
        const char *start;
        const char *equal;
        char key[LEX_KEY_MAX];
        char value[LEX_VALUE_MAX];
        size_t key_len;
        size_t value_len;
        int index;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        length = (size_t)(cursor - start);
        if (first) {
            if (length == 0 || length >= sizeof(parsed->command)) {
                err_set(ST_SYNTAX, "SYNTAX");
                return false;
            }
            for (index = 0; index < (int)length; ++index) {
                if (!isalpha((unsigned char)start[index])) {
                    err_set(ST_SYNTAX, "SYNTAX");
                    return false;
                }
                parsed->command[index] =
                    (char)toupper((unsigned char)start[index]);
            }
            parsed->command[length] = '\0';
            first = false;
            continue;
        }
        equal = memchr(start, '=', length);
        if (equal == NULL || memchr(equal + 1, '=', length - (size_t)(equal - start) - 1) != NULL) {
            err_set(ST_SYNTAX, "SYNTAX");
            return false;
        }
        key_len = (size_t)(equal - start);
        value_len = length - key_len - 1;
        if (key_len == 0 || key_len >= sizeof(key) || value_len == 0 ||
            value_len >= sizeof(value)) {
            err_set(ST_SYNTAX, "SYNTAX");
            return false;
        }
        memcpy(key, start, key_len);
        key[key_len] = '\0';
        memcpy(value, equal + 1, value_len);
        value[value_len] = '\0';
        if (!lex_key_ok(key)) {
            err_set(ST_SYNTAX, "SYNTAX");
            return false;
        }
        if (parsed->count >= LEX_MAX_TOKENS) {
            err_set(ST_RANGE, "RANGE");
            return false;
        }
        for (index = 0; index < parsed->count; ++index) {
            if (strcmp(parsed->tokens[index].key, key) == 0) {
                err_set(ST_BAD_ARG, "ARG");
                return false;
            }
        }
        strcpy(parsed->tokens[parsed->count].key, key);
        strcpy(parsed->tokens[parsed->count].value, value);
        parsed->count += 1;
    }
    if (first) {
        err_set(ST_SYNTAX, "SYNTAX");
        return false;
    }
    return true;
}

const char *lex_get(const LexParsed *parsed, const char *key) {
    int index;
    for (index = 0; index < parsed->count; ++index) {
        if (strcmp(parsed->tokens[index].key, key) == 0) {
            return parsed->tokens[index].value;
        }
    }
    return NULL;
}

static bool lex_allowed(const char *key, const char **keys, int count) {
    int index;
    for (index = 0; index < count; ++index) {
        if (strcmp(key, keys[index]) == 0) {
            return true;
        }
    }
    return false;
}

bool lex_require_keys(const LexParsed *parsed, const char **required,
                      int required_count, const char **optional,
                      int optional_count) {
    int index;
    for (index = 0; index < parsed->count; ++index) {
        const char *key = parsed->tokens[index].key;
        if (!lex_allowed(key, required, required_count) &&
            !lex_allowed(key, optional, optional_count)) {
            err_set(ST_BAD_ARG, "ARG");
            return false;
        }
    }
    for (index = 0; index < required_count; ++index) {
        if (lex_get(parsed, required[index]) == NULL) {
            err_set(ST_BAD_ARG, "ARG");
            return false;
        }
    }
    return true;
}

bool lex_int_field(const LexParsed *parsed, const char *key, int64_t low,
                   int64_t high, int64_t *out) {
    const char *text = lex_get(parsed, key);
    if (text == NULL) {
        err_set(ST_BAD_ARG, "ARG");
        return false;
    }
    return lex_parse_int(text, low, high, out);
}
