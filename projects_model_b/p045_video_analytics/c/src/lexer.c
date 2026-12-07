#include "common.h"

static bool is_space_char(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\v' || ch == '\f';
}

static bool copy_token(const char *src, size_t len, char *dst, size_t cap)
{
    if (len >= cap) {
        return false;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
    return true;
}

static bool bad_arg(const char *field, Err *err)
{
    char detail[96];
    snprintf(detail, sizeof(detail), "field=%s", field);
    err_set(err, ST_BAD_ARG, detail);
    return false;
}

static bool syntax(Err *err)
{
    err_set(err, ST_SYNTAX, "");
    return false;
}

void err_clear(Err *err)
{
    err->code = ST_OK;
    err->detail[0] = '\0';
}

void err_set(Err *err, StatusCode code, const char *detail)
{
    err->code = code;
    snprintf(err->detail, sizeof(err->detail), "%s", detail == NULL ? "" : detail);
}

void lines_reset(Lines *lines)
{
    lines->count = 0;
}

void lines_addf(Lines *lines, const char *fmt, ...)
{
    va_list args;
    if (lines->count >= MAX_LINES) {
        return;
    }
    va_start(args, fmt);
    vsnprintf(lines->text[lines->count], MAX_LINE_TEXT, fmt, args);
    va_end(args);
    lines->count += 1;
}

bool lex_split(const char *line, Lexed *out, Err *err)
{
    size_t index = 0;
    int fields = 0;
    out->cmd[0] = '\0';
    out->nfields = 0;
    while (line[index] != '\0') {
        size_t start;
        size_t len;
        const char *mark;
        Field *field;
        size_t key_len;
        int existing;
        while (line[index] != '\0' && is_space_char(line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        start = index;
        while (line[index] != '\0' && !is_space_char(line[index])) {
            index += 1;
        }
        len = index - start;
        if (out->cmd[0] == '\0') {
            size_t pos;
            if (!copy_token(line + start, len, out->cmd, sizeof(out->cmd))) {
                return syntax(err);
            }
            for (pos = 0; out->cmd[pos] != '\0'; pos += 1) {
                out->cmd[pos] = (char)toupper((unsigned char)out->cmd[pos]);
                if (!isalpha((unsigned char)out->cmd[pos])) {
                    return syntax(err);
                }
            }
            continue;
        }
        if (fields >= MAX_FIELDS) {
            return syntax(err);
        }
        mark = (const char *)memchr(line + start, '=', len);
        if (mark == NULL) {
            return syntax(err);
        }
        key_len = (size_t)(mark - (line + start));
        if (key_len == 0 || key_len + 1 == len) {
            return syntax(err);
        }
        field = &out->fields[fields];
        if (!copy_token(line + start, key_len, field->key, sizeof(field->key))) {
            return syntax(err);
        }
        if (!copy_token(mark + 1, len - key_len - 1, field->value, sizeof(field->value))) {
            return syntax(err);
        }
        for (existing = 0; field->key[existing] != '\0'; existing += 1) {
            if (isupper((unsigned char)field->key[existing])) {
                return syntax(err);
            }
        }
        for (existing = 0; existing < fields; existing += 1) {
            if (strcmp(out->fields[existing].key, field->key) == 0) {
                return syntax(err);
            }
        }
        fields += 1;
    }
    out->nfields = fields;
    if (out->cmd[0] == '\0') {
        return syntax(err);
    }
    return true;
}

bool lex_int(const char *raw, int64_t low, int64_t high, const char *field,
             int64_t *value, Err *err)
{
    size_t index = 0;
    bool negative = false;
    int64_t magnitude = 0;
    if (raw[0] == '-') {
        negative = true;
        index = 1;
    }
    if (raw[index] == '\0') {
        return bad_arg(field, err);
    }
    for (; raw[index] != '\0'; index += 1) {
        int digit;
        if (!isdigit((unsigned char)raw[index])) {
            return bad_arg(field, err);
        }
        digit = raw[index] - '0';
        if (magnitude > (INT64_MAX - digit) / 10) {
            return bad_arg(field, err);
        }
        magnitude = magnitude * 10 + digit;
    }
    magnitude = negative ? -magnitude : magnitude;
    if (magnitude < low || magnitude > high) {
        return bad_arg(field, err);
    }
    *value = magnitude;
    return true;
}

bool lex_label(const char *raw, const char *field, char *dst, size_t cap, Err *err)
{
    size_t len = strlen(raw);
    size_t index;
    if (len == 0 || len > 16 || len >= cap) {
        return bad_arg(field, err);
    }
    for (index = 0; index < len; index += 1) {
        if (!isalnum((unsigned char)raw[index]) && raw[index] != '_' && raw[index] != '-') {
            return bad_arg(field, err);
        }
    }
    memcpy(dst, raw, len + 1);
    return true;
}

const char *lex_find(const Lexed *lexed, const char *key)
{
    int index;
    for (index = 0; index < lexed->nfields; index += 1) {
        if (strcmp(lexed->fields[index].key, key) == 0) {
            return lexed->fields[index].value;
        }
    }
    return NULL;
}

bool lex_take(const Lexed *lexed, const char *key, const char **value, Err *err)
{
    const char *found = lex_find(lexed, key);
    if (found == NULL) {
        return syntax(err);
    }
    *value = found;
    return true;
}

bool lex_check_keys(const Lexed *lexed, const char *const *allowed, int nallowed, Err *err)
{
    int index;
    int slot;
    for (index = 0; index < lexed->nfields; index += 1) {
        bool known = false;
        for (slot = 0; slot < nallowed; slot += 1) {
            if (strcmp(lexed->fields[index].key, allowed[slot]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return syntax(err);
        }
    }
    return true;
}

void lex_render(const Err *err, char *dst, size_t cap)
{
    const char *code;
    switch (err->code) {
        case ST_BAD_ARG: code = "ERR BAD_ARG"; break;
        case ST_NOT_FOUND: code = "ERR NO_ID"; break;
        case ST_DUP: code = "ERR DUP_ID"; break;
        case ST_RANGE: code = "ERR RANGE"; break;
        case ST_UNKNOWN: code = "ERR UNKNOWN_CMD"; break;
        default: code = "ERR SYNTAX"; break;
    }
    if (err->detail[0] == '\0') {
        snprintf(dst, cap, "%s", code);
    } else {
        snprintf(dst, cap, "%s %s", code, err->detail);
    }
}
