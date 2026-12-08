#include "common.h"

#include <stdarg.h>

const char *st_name(StatusCode code) {
    switch (code) {
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_BAD_ARG:
        return "BAD_ARG";
    case ST_RANGE:
        return "RANGE";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_EXISTS:
        return "EXISTS";
    case ST_EMPTY:
        return "EMPTY";
    case ST_LIMIT:
        return "LIMIT";
    case ST_ARG_REQUIRED:
        return "ARG_REQUIRED";
    case ST_DUP_KEY:
        return "DUP_KEY";
    default:
        return "INTERNAL";
    }
}

void err_set(CliError *err, StatusCode code, const char *fmt, ...) {
    va_list ap;
    err->code = code;
    va_start(ap, fmt);
    vsnprintf(err->detail, sizeof err->detail, fmt, ap);
    va_end(ap);
}

const char *args_get(const Args *args, const char *key) {
    int i;
    for (i = 0; i < args->count; ++i) {
        if (strcmp(args->keys[i], key) == 0) {
            return args->values[i];
        }
    }
    return NULL;
}

bool args_has(const Args *args, const char *key) {
    return args_get(args, key) != NULL;
}

static bool ascii_alnum(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
}

bool lex_tokenize(const char *line, LexedLine *out, CliError *err) {
    const char *cursor = line;
    int count = 0;
    memset(out, 0, sizeof *out);
    while (*cursor != '\0') {
        const char *start;
        size_t len;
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
        len = (size_t)(cursor - start);
        if (count == 0) {
            if (len >= sizeof out->cmd) {
                err_set(err, ST_SYNTAX, "command too long");
                return false;
            }
            memcpy(out->cmd, start, len);
            out->cmd[len] = '\0';
            for (size_t i = 0; i < len; ++i) {
                out->cmd[i] = (char)toupper((unsigned char)out->cmd[i]);
            }
        } else {
            if (len >= TOKEN_MAX) {
                err_set(err, ST_SYNTAX, "token too long");
                return false;
            }
            if (count - 1 >= MAX_TOKENS) {
                err_set(err, ST_SYNTAX, "too many tokens");
                return false;
            }
            memcpy(out->tokens[count - 1], start, len);
            out->tokens[count - 1][len] = '\0';
        }
        ++count;
    }
    if (count == 0) {
        err_set(err, ST_SYNTAX, "blank command");
        return false;
    }
    out->count = count - 1;
    return true;
}

bool lex_pairs(const LexedLine *line, const char **allowed, int allowed_n,
               Args *out, CliError *err) {
    int i;
    memset(out, 0, sizeof *out);
    for (i = 0; i < line->count; ++i) {
        char token[TOKEN_MAX];
        char *eq;
        const char *key;
        const char *raw;
        size_t key_len;
        size_t raw_len;
        int j;
        bool known = false;
        memcpy(token, line->tokens[i], sizeof token);
        token[TOKEN_MAX - 1] = '\0';
        eq = strchr(token, '=');
        if (eq == NULL || eq == token || eq[1] == '\0') {
            err_set(err, ST_SYNTAX, "expected key=value");
            return false;
        }
        *eq = '\0';
        key = token;
        raw = eq + 1;
        key_len = strlen(key);
        raw_len = strlen(raw);
        for (j = 0; j < allowed_n; ++j) {
            if (strcmp(key, allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            err_set(err, ST_SYNTAX, "unknown key %s", key);
            return false;
        }
        if (args_get(out, key) != NULL) {
            err_set(err, ST_DUP_KEY, "repeated key %s", key);
            return false;
        }
        if (out->count >= ARG_SLOTS || key_len >= ARG_KEY_MAX || raw_len >= ARG_VAL_MAX) {
            err_set(err, ST_SYNTAX, "argument storage exhausted");
            return false;
        }
        memcpy(out->keys[out->count], key, key_len + 1);
        memcpy(out->values[out->count], raw, raw_len + 1);
        out->count += 1;
    }
    return true;
}

bool lex_int(const char *raw, const char *name, int64_t low, int64_t high,
             int64_t *out, CliError *err) {
    size_t index = 0;
    bool negative = false;
    bool overflow = false;
    int64_t value = 0;
    size_t len = strlen(raw);
    if (len == 0) {
        err_set(err, ST_BAD_ARG, "%s must be an integer", name);
        return false;
    }
    if (raw[0] == '-' || raw[0] == '+') {
        negative = raw[0] == '-';
        index = 1;
    }
    if (index >= len) {
        err_set(err, ST_BAD_ARG, "%s must be an integer", name);
        return false;
    }
    for (; index < len; ++index) {
        int64_t digit;
        char ch = raw[index];
        if (ch < '0' || ch > '9') {
            err_set(err, ST_BAD_ARG, "%s must be an integer", name);
            return false;
        }
        digit = (int64_t)(ch - '0');
        if (value > (INT64_MAX - digit) / 10) {
            overflow = true;
        } else {
            value = value * 10 + digit;
        }
    }
    if (negative) {
        value = -value;
    }
    if (overflow || value < low || value > high) {
        err_set(err, ST_RANGE, "%s out of range", name);
        return false;
    }
    *out = value;
    return true;
}

bool lex_id(const char *raw, char out[LEX_ID_MAX + 1], CliError *err) {
    size_t len = strlen(raw);
    size_t i;
    if (len < 1 || len > LEX_ID_MAX) {
        err_set(err, ST_BAD_ARG, "id value");
        return false;
    }
    for (i = 0; i < len; ++i) {
        char ch = raw[i];
        if (!ascii_alnum(ch) && ch != '_' && ch != '-') {
            err_set(err, ST_BAD_ARG, "id value");
            return false;
        }
    }
    memcpy(out, raw, len + 1);
    return true;
}

bool lex_path(const char *raw, char out[LEX_PATH_MAX + 1], CliError *err) {
    size_t len = strlen(raw);
    size_t i;
    if (len < 1 || len > LEX_PATH_MAX || raw[0] != '/') {
        err_set(err, ST_BAD_ARG, "path value");
        return false;
    }
    for (i = 0; i < len; ++i) {
        unsigned char ch = (unsigned char)raw[i];
        if (ch < 33 || ch > 126) {
            err_set(err, ST_BAD_ARG, "path value");
            return false;
        }
    }
    memcpy(out, raw, len + 1);
    return true;
}

bool lex_tier(const char *raw, char out[LEX_TIER_MAX + 1], CliError *err) {
    size_t len = strlen(raw);
    size_t i;
    if (len < 1 || len > LEX_TIER_MAX) {
        err_set(err, ST_BAD_ARG, "tier value");
        return false;
    }
    for (i = 0; i < len; ++i) {
        char ch = raw[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9')
                  || ch == '_' || ch == '-';
        if (!ok) {
            err_set(err, ST_BAD_ARG, "tier value");
            return false;
        }
    }
    memcpy(out, raw, len + 1);
    return true;
}

bool lex_status(const char *raw, char out[9], CliError *err) {
    if (strcmp(raw, "active") != 0 && strcmp(raw, "archived") != 0) {
        err_set(err, ST_BAD_ARG, "status value");
        return false;
    }
    strcpy(out, raw);
    return true;
}

bool lex_choice(const char *raw, const char *name, const char **choices, int n,
                char *out, size_t out_cap, CliError *err) {
    int i;
    for (i = 0; i < n; ++i) {
        if (strcmp(raw, choices[i]) == 0) {
            size_t len = strlen(raw);
            if (len + 1 > out_cap) {
                err_set(err, ST_SYNTAX, "%s value too long", name);
                return false;
            }
            strcpy(out, raw);
            return true;
        }
    }
    err_set(err, ST_BAD_ARG, "%s value", name);
    return false;
}
