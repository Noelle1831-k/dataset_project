#include "common.h"

static bool ascii_alpha(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool lower_alpha(char ch) {
    return ch >= 'a' && ch <= 'z';
}

const char *lex_get(const Parsed *parsed, const char *key) {
    for (int index = 0; index < parsed->argc; ++index) {
        if (strcmp(parsed->keys[index], key) == 0) {
            return parsed->vals[index];
        }
    }
    return NULL;
}

bool lex_has(const Parsed *parsed, const char *key) {
    return lex_get(parsed, key) != NULL;
}

bool lex_only(const Parsed *parsed, const char *const *allowed, int count) {
    for (int index = 0; index < parsed->argc; ++index) {
        bool known = false;
        for (int check = 0; check < count; ++check) {
            if (strcmp(parsed->keys[index], allowed[check]) == 0) {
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

StatusCode lex_int(const Parsed *parsed, const char *key, int *out,
                   bool required, int fallback, int low, int high) {
    const char *text = lex_get(parsed, key);
    if (text == NULL) {
        if (required) {
            return ST_SYNTAX;
        }
        *out = fallback;
        return ST_OK;
    }
    if (*text == '\0') {
        return ST_BAD_ARG;
    }
    errno = 0;
    char *end = NULL;
    long long value = strtoll(text, &end, 10);
    if (errno == ERANGE || end == text || *end != '\0' ||
        value < INT_MIN || value > INT_MAX) {
        return ST_BAD_ARG;
    }
    if (value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = (int)value;
    return ST_OK;
}

StatusCode lex_parse_line(const char *line, Parsed *out) {
    char work[MAX_LINE];
    size_t length = strlen(line);
    if (length >= sizeof(work)) {
        return ST_SYNTAX;
    }
    memcpy(work, line, length + 1);
    memset(out, 0, sizeof(*out));
    char *token = strtok(work, " \t\r\n\v\f");
    if (token == NULL) {
        return ST_EMPTY;
    }
    if (strlen(token) >= sizeof(out->command)) {
        return ST_SYNTAX;
    }
    for (const char *cursor = token; *cursor != '\0'; ++cursor) {
        if (!ascii_alpha(*cursor)) {
            return ST_SYNTAX;
        }
    }
    strcpy(out->command, token);
    token = strtok(NULL, " \t\r\n\v\f");
    while (token != NULL) {
        if (out->argc >= MAX_ARGS || strlen(token) > MAX_TOKEN) {
            return ST_SYNTAX;
        }
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || strchr(equals + 1, '=') != NULL ||
            *(equals + 1) == '\0') {
            return ST_SYNTAX;
        }
        size_t key_len = (size_t)(equals - token);
        if (key_len == 0 || key_len >= sizeof(out->keys[0])) {
            return ST_SYNTAX;
        }
        for (size_t index = 0; index < key_len; ++index) {
            if (!lower_alpha(token[index])) {
                return ST_SYNTAX;
            }
        }
        for (int index = 0; index < out->argc; ++index) {
            if (strlen(out->keys[index]) == key_len &&
                strncmp(out->keys[index], token, key_len) == 0) {
                return ST_SYNTAX;
            }
        }
        memcpy(out->keys[out->argc], token, key_len);
        out->keys[out->argc][key_len] = '\0';
        strcpy(out->vals[out->argc], equals + 1);
        out->argc += 1;
        token = strtok(NULL, " \t\r\n\v\f");
    }
    return ST_OK;
}
