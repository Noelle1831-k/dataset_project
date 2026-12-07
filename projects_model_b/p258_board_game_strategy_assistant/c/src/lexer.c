#include "common.h"

static void copy_lower(char *dest, size_t cap, const char *source)
{
    size_t i = 0;
    while (source[i] != '\0' && i + 1 < cap) {
        dest[i] = (char)tolower((unsigned char)source[i]);
        i++;
    }
    dest[i] = '\0';
}

void lex_fail(char *err, const char *code)
{
    if (err != NULL) {
        snprintf(err, 32, "%s", code);
    }
}

bool lex_blank(const char *raw)
{
    size_t i;
    for (i = 0; raw[i] != '\0'; i++) {
        if (!isspace((unsigned char)raw[i])) {
            return false;
        }
    }
    return true;
}

StatusCode lex_parse_line(const char *raw, LexLine *line, char *err)
{
    char buffer[512];
    char *token;
    bool command_seen = false;
    memset(line, 0, sizeof(*line));
    snprintf(buffer, sizeof(buffer), "%s", raw);
    token = strtok(buffer, " \t\r\n");
    if (token == NULL) {
        lex_fail(err, "SYNTAX");
        return ST_EMPTY;
    }
    snprintf(line->command, sizeof(line->command), "%s", token);
    for (size_t i = 0; line->command[i] != '\0'; i++) {
        line->command[i] = (char)toupper((unsigned char)line->command[i]);
    }
    command_seen = true;
    if (strcmp(line->command, "EXIT") == 0 ||
        strcmp(line->command, "QUIT") == 0) {
        return ST_OK;
    }
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        char *equals = strchr(token, '=');
        if (!command_seen || line->count >= MAX_FIELDS) {
            lex_fail(err, "SYNTAX");
            return ST_BAD_ARG;
        }
        if (equals == NULL || equals == token || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL) {
            lex_fail(err, "SYNTAX");
            return ST_BAD_ARG;
        }
        *equals = '\0';
        copy_lower(line->fields[line->count].key, KEY_LEN, token);
        snprintf(line->fields[line->count].value, VALUE_LEN, "%s", equals + 1);
        for (int j = 0; j < line->count; j++) {
            if (strcmp(line->fields[j].key,
                       line->fields[line->count].key) == 0) {
                lex_fail(err, "SYNTAX");
                return ST_BAD_ARG;
            }
        }
        line->count++;
        token = strtok(NULL, " \t\r\n");
    }
    return ST_OK;
}

const char *lex_get(const LexLine *line, const char *key)
{
    for (int i = 0; i < line->count; i++) {
        if (strcmp(line->fields[i].key, key) == 0) {
            return line->fields[i].value;
        }
    }
    return NULL;
}

const char *lex_require(const LexLine *line, const char *key, char *err)
{
    const char *value = lex_get(line, key);
    if (value == NULL) {
        lex_fail(err, "BAD_ARG");
    }
    return value;
}

static StatusCode parse_int_text(const char *text, int64_t low, int64_t high,
                                 int64_t *out, char *err)
{
    char *end = NULL;
    int64_t value;
    if (text == NULL || text[0] == '\0') {
        lex_fail(err, "BAD_ARG");
        return ST_BAD_ARG;
    }
    errno = 0;
    value = (int64_t)strtoll(text, &end, 10);
    if (end == text || end == NULL || *end != '\0') {
        lex_fail(err, "BAD_ARG");
        return ST_BAD_ARG;
    }
    if (errno == ERANGE || value < low || value > high) {
        lex_fail(err, "BOUNDS");
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_required_int(const LexLine *line, const char *key,
                            int64_t low, int64_t high, int64_t *out, char *err)
{
    const char *text = lex_require(line, key, err);
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    return parse_int_text(text, low, high, out, err);
}

StatusCode lex_optional_int(const LexLine *line, const char *key,
                            int64_t fallback, int64_t low, int64_t high,
                            int64_t *out, char *err)
{
    const char *text = lex_get(line, key);
    if (text == NULL) {
        *out = fallback;
        return ST_OK;
    }
    return parse_int_text(text, low, high, out, err);
}

bool lex_token_ok(const char *text)
{
    size_t length = strlen(text);
    if (length == 0 || length > 32 || !isalpha((unsigned char)text[0])) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        if (!isalnum((unsigned char)text[i]) && text[i] != '_' &&
            text[i] != '-') {
            return false;
        }
    }
    return true;
}

bool lex_faction_ok(const char *text)
{
    return strcmp(text, "A") == 0 || strcmp(text, "B") == 0;
}

StatusCode lex_required_id(const LexLine *line, const char *key,
                           char *dest, size_t cap, char *err)
{
    const char *text = lex_require(line, key, err);
    size_t length;
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    length = strlen(text);
    if (length == 0 || length >= cap || !isalpha((unsigned char)text[0])) {
        lex_fail(err, "BAD_ARG");
        return ST_BAD_ARG;
    }
    for (size_t i = 0; i < length; i++) {
        if (!isalnum((unsigned char)text[i]) && text[i] != '_') {
            lex_fail(err, "BAD_ARG");
            return ST_BAD_ARG;
        }
    }
    snprintf(dest, cap, "%s", text);
    return ST_OK;
}

StatusCode lex_required_token(const LexLine *line, const char *key,
                              char *dest, size_t cap, char *err)
{
    const char *text = lex_require(line, key, err);
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    if (!lex_token_ok(text) || strlen(text) >= cap) {
        lex_fail(err, "BAD_ARG");
        return ST_BAD_ARG;
    }
    snprintf(dest, cap, "%s", text);
    return ST_OK;
}
