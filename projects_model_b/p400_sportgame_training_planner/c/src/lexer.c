#include "common.h"

static bool valid_key(const char *key)
{
    size_t length = strlen(key);
    if (length == 0 || length > 12) {
        return false;
    }
    if (key[0] < 'a' || key[0] > 'z') {
        return false;
    }
    for (size_t i = 1; i < length; i++) {
        char ch = key[i];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}

static bool valid_value(const char *value)
{
    size_t length = strlen(value);
    if (length == 0 || length > 31) {
        return false;
    }
    size_t start = value[0] == '-' ? 1 : 0;
    if (start == length) {
        return false;
    }
    for (size_t i = start; i < length; i++) {
        char ch = value[i];
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
              || (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}

LexResult lex_parse_line(const char *line, LexCommand *out)
{
    char work[512];
    memset(out, 0, sizeof(*out));
    if (strlen(line) >= sizeof(work)) {
        return LEX_SYNTAX;
    }
    snprintf(work, sizeof(work), "%s", line);
    char *token = strtok(work, " \t\r\n\v\f");
    if (token == NULL) {
        return LEX_BLANK;
    }
    if (strlen(token) >= CMD_CAP) {
        return LEX_SYNTAX;
    }
    for (size_t i = 0; token[i] != '\0'; i++) {
        if (token[i] < 'A' || token[i] > 'Z') {
            return LEX_SYNTAX;
        }
    }
    snprintf(out->command, sizeof(out->command), "%s", token);
    while ((token = strtok(NULL, " \t\r\n\v\f")) != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || out->count >= MAX_FIELD_PAIRS) {
            return LEX_SYNTAX;
        }
        *equals = '\0';
        char *key = token;
        char *value = equals + 1;
        if (!valid_key(key) || !valid_value(value)
            || strlen(key) >= KEY_CAP || strlen(value) >= VALUE_CAP) {
            return LEX_SYNTAX;
        }
        for (int i = 0; i < out->count; i++) {
            if (strcmp(out->keys[i], key) == 0) {
                return LEX_SYNTAX;
            }
        }
        snprintf(out->keys[out->count], KEY_CAP, "%s", key);
        snprintf(out->vals[out->count], VALUE_CAP, "%s", value);
        out->count++;
    }
    return LEX_OK;
}

bool lex_require(const LexCommand *cmd, const char *const *required, int required_count,
                 const char *const *optional, int optional_count)
{
    for (int i = 0; i < cmd->count; i++) {
        bool allowed = false;
        for (int r = 0; r < required_count; r++) {
            if (strcmp(cmd->keys[i], required[r]) == 0) {
                allowed = true;
            }
        }
        for (int o = 0; o < optional_count; o++) {
            if (strcmp(cmd->keys[i], optional[o]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return false;
        }
    }
    for (int r = 0; r < required_count; r++) {
        if (lex_get(cmd, required[r]) == NULL) {
            return false;
        }
    }
    return true;
}

const char *lex_get(const LexCommand *cmd, const char *key)
{
    for (int i = 0; i < cmd->count; i++) {
        if (strcmp(cmd->keys[i], key) == 0) {
            return cmd->vals[i];
        }
    }
    return NULL;
}

bool lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *value)
{
    if (raw == NULL) {
        return false;
    }
    size_t length = strlen(raw);
    if (length == 0 || length > 9) {
        return false;
    }
    int64_t parsed = 0;
    for (size_t i = 0; i < length; i++) {
        if (raw[i] < '0' || raw[i] > '9') {
            return false;
        }
        parsed = parsed * 10 + (int64_t)(raw[i] - '0');
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}

bool lex_decode_int(const LexCommand *cmd, const char *key, int64_t low, int64_t high,
                    int64_t *value)
{
    return lex_parse_int(lex_get(cmd, key), low, high, value);
}
