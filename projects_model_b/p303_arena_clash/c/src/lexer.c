#include "common.h"

static void lex_copy_lower(char *out, size_t capacity, const char *text)
{
    size_t i = 0;

    while (text[i] != '\0' && i + 1 < capacity) {
        out[i] = (char)tolower((unsigned char)text[i]);
        i++;
    }
    out[i] = '\0';
}

static bool lex_is_ascii_letter(char ch)
{
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

const char *lex_tokenize(char *line, TokenizedLine *line_out)
{
    char *token;
    char *equals;
    size_t i;

    memset(line_out, 0, sizeof(*line_out));
    token = strtok(line, " \t\r\n\f\v");
    if (token == NULL) {
        return NULL;
    }
    for (i = 0; token[i] != '\0' && i + 1 < sizeof(line_out->command); i++) {
        if (!lex_is_ascii_letter(token[i])) {
            return "SYNTAX";
        }
        line_out->command[i] = (char)toupper((unsigned char)token[i]);
    }
    if (token[i] != '\0') {
        return "SYNTAX";
    }
    line_out->command[i] = '\0';

    while ((token = strtok(NULL, " \t\r\n\f\v")) != NULL) {
        if (line_out->arg_count >= AD_MAX_ARGS) {
            return "SYNTAX";
        }
        equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL) {
            return "SYNTAX";
        }
        *equals = '\0';
        LexArg *arg = &line_out->args[line_out->arg_count];
        lex_copy_lower(arg->key, sizeof(arg->key), token);
        arg->value = equals + 1;
        for (i = 0; i < line_out->arg_count; i++) {
            if (strcmp(line_out->args[i].key, arg->key) == 0) {
                return "DUPLICATE_KEY";
            }
        }
        line_out->arg_count++;
    }
    return NULL;
}

const char *lex_arg_get(const TokenizedLine *line, const char *key)
{
    size_t i;

    for (i = 0; i < line->arg_count; i++) {
        if (strcmp(line->args[i].key, key) == 0) {
            return line->args[i].value;
        }
    }
    return NULL;
}

const char *lex_arg_or(const TokenizedLine *line, const char *key,
                       const char *fallback)
{
    const char *value = lex_arg_get(line, key);
    return value != NULL ? value : fallback;
}

const char *lex_check_keys(const TokenizedLine *line,
                           const char *const *required, size_t required_count,
                           const char *const *optional, size_t optional_count)
{
    size_t i;
    size_t j;

    for (i = 0; i < line->arg_count; i++) {
        bool allowed = false;
        for (j = 0; j < required_count; j++) {
            if (strcmp(line->args[i].key, required[j]) == 0) {
                allowed = true;
            }
        }
        for (j = 0; j < optional_count; j++) {
            if (strcmp(line->args[i].key, optional[j]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return "UNKNOWN_KEY";
        }
    }
    for (j = 0; j < required_count; j++) {
        if (lex_arg_get(line, required[j]) == NULL) {
            return "ARGS";
        }
    }
    return NULL;
}

const char *lex_parse_int(const char *raw, int low, int high, int *value)
{
    const char *cursor = raw;
    bool negative = false;
    bool saw_digit = false;
    bool underscore = false;
    long long magnitude = 0;

    if (*cursor == '+' || *cursor == '-') {
        negative = *cursor == '-';
        cursor++;
    }
    while (*cursor != '\0') {
        char ch = *cursor;
        if (ch >= '0' && ch <= '9') {
            saw_digit = true;
            underscore = false;
            if (magnitude <= LLONG_MAX / 10) {
                magnitude = magnitude * 10 + (ch - '0');
            }
        } else if (ch == '_' && saw_digit && !underscore &&
                   cursor[1] >= '0' && cursor[1] <= '9') {
            underscore = true;
        } else {
            return "BAD_INT";
        }
        cursor++;
    }
    if (!saw_digit || underscore || magnitude > high) {
        return underscore ? "BAD_INT" : "RANGE";
    }
    if (negative) {
        magnitude = -magnitude;
    }
    if (magnitude < low || magnitude > high) {
        return "RANGE";
    }
    *value = (int)magnitude;
    return NULL;
}

const char *lex_parse_choice(const char *raw, const char *const *choices,
                             size_t choice_count, char *normalized,
                             size_t normalized_size)
{
    size_t i;

    lex_copy_lower(normalized, normalized_size, raw);
    for (i = 0; i < choice_count; i++) {
        if (strcmp(normalized, choices[i]) == 0) {
            return NULL;
        }
    }
    return "BAD_CHOICE";
}

bool lex_valid_slug(const char *raw)
{
    size_t i;

    if (raw == NULL || raw[0] == '\0' || strlen(raw) > AD_ID_MAX) {
        return false;
    }
    for (i = 0; raw[i] != '\0'; i++) {
        char ch = raw[i];
        if (!(ch >= 'a' && ch <= 'z') && !(ch >= '0' && ch <= '9') &&
            ch != '_') {
            return false;
        }
    }
    return true;
}
