#include "common.h"

static bool lex_is_space(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r'
        || ch == '\f' || ch == '\v';
}

void lex_upper(char *text)
{
    size_t i;
    for (i = 0; text[i] != '\0'; i++) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
}

bool lex_is_valid_id(const char *text)
{
    size_t i;
    size_t len;
    if (text == NULL) {
        return false;
    }
    len = strlen(text);
    if (len == 0 || len > LEX_MAX_ID) {
        return false;
    }
    for (i = 0; i < len; i++) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

StatusCode lex_split(const char *line, LexCommand *cmd)
{
    char buf[LEX_LINE_MAX];
    size_t len;
    size_t pos = 0;
    size_t start;
    size_t i;

    if (line == NULL) {
        return ST_SYNTAX;
    }
    len = strlen(line);
    if (len >= sizeof(buf)) {
        return ST_SYNTAX;
    }
    memcpy(buf, line, len + 1);
    cmd->nfields = 0;
    cmd->name[0] = '\0';
    while (buf[pos] != '\0' && lex_is_space(buf[pos])) {
        pos++;
    }
    if (buf[pos] == '\0') {
        return ST_SYNTAX;
    }
    start = pos;
    while (buf[pos] != '\0' && !lex_is_space(buf[pos])) {
        pos++;
    }
    if (pos - start == 0 || pos - start >= LEX_TOKEN_MAX) {
        return ST_SYNTAX;
    }
    memcpy(cmd->name, buf + start, pos - start);
    cmd->name[pos - start] = '\0';
    lex_upper(cmd->name);
    while (buf[pos] != '\0') {
        char token[LEX_TOKEN_MAX];
        char keybuf[LEX_TOKEN_MAX];
        char *eq;
        size_t tlen;
        while (buf[pos] != '\0' && lex_is_space(buf[pos])) {
            pos++;
        }
        if (buf[pos] == '\0') {
            break;
        }
        start = pos;
        while (buf[pos] != '\0' && !lex_is_space(buf[pos])) {
            pos++;
        }
        tlen = pos - start;
        if (tlen == 0 || tlen >= LEX_TOKEN_MAX || cmd->nfields >= LEX_FIELDS_MAX) {
            return ST_SYNTAX;
        }
        memcpy(token, buf + start, tlen);
        token[tlen] = '\0';
        eq = strchr(token, '=');
        if (eq == NULL || eq == token || strchr(eq + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        if (*(eq + 1) == '\0') {
            return ST_SYNTAX;
        }
        memcpy(keybuf, token, (size_t)(eq - token));
        keybuf[(size_t)(eq - token)] = '\0';
        for (i = 0; i < (size_t)cmd->nfields; i++) {
            if (strcmp(cmd->fields[i].key, keybuf) == 0) {
                return ST_SYNTAX;
            }
        }
        memcpy(cmd->fields[cmd->nfields].key, keybuf, strlen(keybuf) + 1);
        memcpy(cmd->fields[cmd->nfields].value, eq + 1, strlen(eq + 1) + 1);
        cmd->nfields++;
    }
    return ST_OK;
}

const char *lex_field(const LexCommand *cmd, const char *key)
{
    int i;
    for (i = 0; i < cmd->nfields; i++) {
        if (strcmp(cmd->fields[i].key, key) == 0) {
            return cmd->fields[i].value;
        }
    }
    return NULL;
}

StatusCode lex_require(const LexCommand *cmd, const char *key, const char **out)
{
    const char *value = lex_field(cmd, key);
    if (value == NULL) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out)
{
    size_t i = 0;
    bool negative = false;
    int64_t value = 0;

    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        i = 1;
    }
    if (text[i] == '\0') {
        return ST_BAD_ARG;
    }
    for (; text[i] != '\0'; i++) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return ST_BAD_ARG;
        }
        if (value > INT64_C(1000000000000000)) {
            return ST_RANGE;
        }
        value = value * 10 + (int64_t)(ch - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_require_int(const LexCommand *cmd, const char *key, int64_t low,
                           int64_t high, int64_t *out)
{
    const char *text = NULL;
    StatusCode rc = lex_require(cmd, key, &text);
    if (rc != ST_OK) {
        return rc;
    }
    return lex_parse_int(text, low, high, out);
}

StatusCode lex_optional_int(const LexCommand *cmd, const char *key, int64_t low,
                            int64_t high, int64_t fallback, int64_t *out)
{
    const char *text = lex_field(cmd, key);
    if (text == NULL) {
        *out = fallback;
        return ST_OK;
    }
    return lex_parse_int(text, low, high, out);
}

StatusCode lex_reject_unknown(const LexCommand *cmd, const char *const *allowed,
                              int nallowed)
{
    int i;
    int j;
    for (i = 0; i < cmd->nfields; i++) {
        bool found = false;
        for (j = 0; j < nallowed; j++) {
            if (strcmp(cmd->fields[i].key, allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
