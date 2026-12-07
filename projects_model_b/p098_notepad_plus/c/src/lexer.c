#include "common.h"

void result_ok(OpResult *out, const char *line)
{
    out->ok = 1;
    out->nlines = 0;
    out->code[0] = '\0';
    result_add(out, line);
}

void result_add(OpResult *out, const char *line)
{
    if (out->nlines < MAX_RESULT_LINES) {
        snprintf(out->lines[out->nlines], MAX_LINE_LEN, "%s", line);
        out->nlines += 1;
    }
}

void result_err(OpResult *out, const char *code)
{
    out->ok = 0;
    out->nlines = 0;
    snprintf(out->code, sizeof(out->code), "%s", code);
}

static void field_add(Args *args, const char *key, const char *value)
{
    if (args->count >= MAX_FIELDS) {
        return;
    }
    snprintf(args->items[args->count].key, MAX_KEY, "%s", key);
    snprintf(args->items[args->count].value, MAX_TEXT + 1, "%s", value);
    args->count += 1;
}

bool lex_parse_line(char *line, ParsedLine *out)
{
    char *token;
    memset(out, 0, sizeof(*out));
    token = strtok(line, " \t\r\n");
    if (token == NULL) {
        snprintf(out->code, sizeof(out->code), "SYNTAX");
        return false;
    }
    snprintf(out->verb, sizeof(out->verb), "%s", token);
    for (int index = 0; out->verb[index] != '\0'; index += 1) {
        out->verb[index] = (char)toupper((unsigned char)out->verb[index]);
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || strlen(token) > MAX_TEXT + MAX_KEY) {
            snprintf(out->code, sizeof(out->code), "SYNTAX");
            return false;
        }
        *equals = '\0';
        if (strlen(equals + 1) > MAX_TEXT || lex_arg(&out->args, token) != NULL ||
            out->args.count >= MAX_FIELDS) {
            snprintf(out->code, sizeof(out->code), "SYNTAX");
            return false;
        }
        field_add(&out->args, token, equals + 1);
    }
    out->ok = 1;
    return true;
}

bool lex_parse_int(const char *value, int64_t low, int64_t high, int64_t *out)
{
    size_t start = 0;
    bool negative = false;
    int64_t number = 0;
    if (value == NULL || value[0] == '\0') {
        return false;
    }
    if (value[0] == '-') {
        negative = true;
        start = 1;
    }
    if (value[start] == '\0' || strlen(value + start) > 12) {
        return false;
    }
    for (size_t index = start; value[index] != '\0'; index += 1) {
        if (!isdigit((unsigned char)value[index])) {
            return false;
        }
        number = number * 10 + (value[index] - '0');
    }
    if (negative) {
        number = -number;
    }
    if (number < low || number > high) {
        return false;
    }
    *out = number;
    return true;
}

const char *lex_arg(const Args *args, const char *key)
{
    for (int index = 0; index < args->count; index += 1) {
        if (strcmp(args->items[index].key, key) == 0) {
            return args->items[index].value;
        }
    }
    return NULL;
}

bool lex_clean_keys(const Args *args, const char *const *allowed, int count)
{
    for (int index = 0; index < args->count; index += 1) {
        bool found = false;
        for (int check = 0; check < count; check += 1) {
            if (strcmp(args->items[index].key, allowed[check]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

bool lex_require(const Args *args, const char *const *names, int count)
{
    for (int index = 0; index < count; index += 1) {
        const char *value = lex_arg(args, names[index]);
        if (value == NULL || value[0] == '\0') {
            return false;
        }
    }
    return true;
}

void lex_decode(const char *raw, char *out)
{
    size_t index = 0;
    while (raw[index] != '\0' && index < MAX_TEXT) {
        if (raw[index] == '_') {
            out[index] = ' ';
        } else if (raw[index] == '~') {
            out[index] = '\n';
        } else {
            out[index] = raw[index];
        }
        index += 1;
    }
    out[index] = '\0';
}

bool lex_text_ok(const char *raw)
{
    size_t length = strlen(raw);
    if (length > MAX_TEXT) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        if (raw[index] < 32 || raw[index] > 126) {
            return false;
        }
    }
    return true;
}

bool lex_theme_ok(const char *value)
{
    return strcmp(value, "light") == 0 || strcmp(value, "dark") == 0 ||
           strcmp(value, "solar") == 0 || strcmp(value, "mono") == 0;
}

bool lex_status_ok(const char *value)
{
    return strcmp(value, "active") == 0 || strcmp(value, "archived") == 0;
}

static bool ascii_alpha(char ch)
{
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

static bool ascii_digit(char ch)
{
    return ch >= '0' && ch <= '9';
}

bool lex_id_ok(const char *value)
{
    size_t length = strlen(value);
    if (length < 1 || length > MAX_ID || !ascii_alpha(value[0])) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        if (!ascii_alpha(value[index]) && !ascii_digit(value[index]) && value[index] != '_') {
            return false;
        }
    }
    return true;
}

bool lex_title_ok(const char *value)
{
    size_t length = strlen(value);
    if (length < 1 || length > MAX_TITLE) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        if (!ascii_alpha(value[index]) && !ascii_digit(value[index]) &&
            value[index] != '_' && value[index] != '-') {
            return false;
        }
    }
    return true;
}

void lex_lower_copy(const char *src, char *dst, int cap)
{
    int index = 0;
    while (src[index] != '\0' && index < cap - 1) {
        dst[index] = (char)tolower((unsigned char)src[index]);
        index += 1;
    }
    dst[index] = '\0';
}
