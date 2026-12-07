#include "common.h"

char g_error_code[24] = "BAD_ARGS";

int cli_fail(const char *code) {
    strncpy(g_error_code, code, sizeof(g_error_code) - 1);
    g_error_code[sizeof(g_error_code) - 1] = '\0';
    return -1;
}

int lex_split(char *line, TokenList *tokens) {
    size_t count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n') {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= TOKEN_MAX) {
            return cli_fail("SYNTAX");
        }
        tokens->items[count++] = cursor;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\r' && *cursor != '\n') {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    tokens->count = count;
    return 0;
}

int lex_partition(const TokenList *tokens, size_t start, Parsed *parsed) {
    parsed->npos = 0;
    parsed->nfields = 0;
    for (size_t index = start; index < tokens->count; ++index) {
        char *token = tokens->items[index];
        char *mark = strchr(token, '=');
        if (mark != NULL) {
            if (mark == token || mark[1] == '\0' || strchr(mark + 1, '=') != NULL) {
                return cli_fail("SYNTAX");
            }
            *mark = '\0';
            if (parsed->nfields >= FIELD_MAX) {
                return cli_fail("SYNTAX");
            }
            for (size_t prior = 0; prior < parsed->nfields; ++prior) {
                if (strcmp(parsed->keys[prior], token) == 0) {
                    return cli_fail("SYNTAX");
                }
            }
            parsed->keys[parsed->nfields] = token;
            parsed->values[parsed->nfields] = mark + 1;
            parsed->nfields++;
        } else {
            if (parsed->nfields > 0 || parsed->npos >= FIELD_MAX) {
                return cli_fail("SYNTAX");
            }
            parsed->positionals[parsed->npos++] = token;
        }
    }
    return 0;
}

int lex_uint(const char *raw, int64_t low, int64_t high, int64_t *out) {
    if (raw == NULL || *raw == '\0') {
        return cli_fail("BAD_ARGS");
    }
    int64_t value = 0;
    for (const char *cursor = raw; *cursor != '\0'; ++cursor) {
        if (*cursor < '0' || *cursor > '9') {
            return cli_fail("BAD_ARGS");
        }
        int64_t digit = (int64_t)(*cursor - '0');
        if (value > (INT64_MAX - digit) / 10) {
            return cli_fail("BAD_ARGS");
        }
        value = value * 10 + digit;
    }
    if (value < low || value > high) {
        return cli_fail("BAD_ARGS");
    }
    *out = value;
    return 0;
}

int lex_id(const char *raw, const char **out) {
    if (raw == NULL) {
        return cli_fail("BAD_ARGS");
    }
    size_t length = strlen(raw);
    if (length < 1 || length > ROUTE_ID_MAX) {
        return cli_fail("BAD_ARGS");
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = raw[index];
        bool valid = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                     (ch >= '0' && ch <= '9') || ch == '_';
        if (!valid) {
            return cli_fail("BAD_ARGS");
        }
    }
    *out = raw;
    return 0;
}

int lex_require(const Parsed *parsed, const char *const *required, size_t count) {
    for (size_t index = 0; index < parsed->nfields; ++index) {
        bool allowed = false;
        for (size_t check = 0; check < count; ++check) {
            if (strcmp(parsed->keys[index], required[check]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return cli_fail("BAD_ARGS");
        }
    }
    for (size_t check = 0; check < count; ++check) {
        if (lex_field(parsed, required[check]) == NULL) {
            return cli_fail("SYNTAX");
        }
    }
    return 0;
}

const char *lex_field(const Parsed *parsed, const char *key) {
    for (size_t index = 0; index < parsed->nfields; ++index) {
        if (strcmp(parsed->keys[index], key) == 0) {
            return parsed->values[index];
        }
    }
    return NULL;
}
