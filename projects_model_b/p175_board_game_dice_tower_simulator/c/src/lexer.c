#include "common.h"

static void lex_copy_lower(char *dest, size_t cap, const char *source, size_t length)
{
    size_t i = 0;
    while (i + 1 < cap && i < length) {
        dest[i] = (char)tolower((unsigned char)source[i]);
        i++;
    }
    dest[i] = '\0';
}

static void lex_copy_raw(char *dest, size_t cap, const char *source, size_t length)
{
    size_t i = 0;
    while (i + 1 < cap && i < length) {
        dest[i] = source[i];
        i++;
    }
    dest[i] = '\0';
}

StatusCode lex_tokenize(const char *line, LexLine *out)
{
    const char *cursor = line;
    char token[LEX_KEY_CAP + LEX_VALUE_CAP + 2];
    size_t length = 0;

    memset(out, 0, sizeof(*out));
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor++;
    }
    if (*cursor == '\0') {
        return ST_EMPTY;
    }
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (length + 1 >= LEX_CMD_CAP) {
            return ST_BAD_ARG;
        }
        out->command[length++] = (char)toupper((unsigned char)*cursor);
        cursor++;
    }
    out->command[length] = '\0';
    while (*cursor != '\0') {
        size_t used = 0;

        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (used + 1 >= sizeof(out->raw[0])) {
                return ST_BAD_ARG;
            }
            token[used++] = *cursor;
            cursor++;
        }
        token[used] = '\0';
        if (out->count >= LEX_MAX_TOKENS) {
            return ST_BAD_ARG;
        }
        lex_copy_raw(out->raw[out->count], sizeof(out->raw[0]), token, used);
        out->count++;
    }
    return ST_OK;
}

bool lex_decode_int(const char *text, int64_t *out)
{
    size_t start = 0;
    size_t digits;
    int64_t value = 0;
    bool negative = false;

    if (text == NULL || text[0] == '\0') {
        return false;
    }
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    digits = strlen(text) - start;
    if (digits == 0 || digits > 10) {
        return false;
    }
    for (size_t i = start; text[i] != '\0'; i++) {
        if (!isdigit((unsigned char)text[i])) {
            return false;
        }
        value = value * 10 + (text[i] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < -2147483647LL || value > 2147483647LL) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_check_keys(LexLine *line, const char *const *allowed, int allowed_count,
                    char error[8])
{
    for (int i = 0; i < line->count; i++) {
        const char *equals = strchr(line->raw[i], '=');
        bool known = false;
        size_t key_length;
        size_t value_length;
        if (equals == NULL || strchr(equals + 1, '=') != NULL) {
            strcpy(error, "SYNTAX");
            return false;
        }
        key_length = (size_t)(equals - line->raw[i]);
        value_length = strlen(equals + 1);
        if (key_length == 0 || key_length >= LEX_KEY_CAP || value_length == 0 ||
            value_length >= LEX_VALUE_CAP) {
            strcpy(error, "SYNTAX");
            return false;
        }
        for (size_t j = 0; j < key_length; j++) {
            if (!isalpha((unsigned char)line->raw[i][j])) {
                strcpy(error, "SYNTAX");
                return false;
            }
        }
        lex_copy_lower(line->keys[i], LEX_KEY_CAP, line->raw[i], key_length);
        lex_copy_raw(line->values[i], LEX_VALUE_CAP, equals + 1, value_length);
        for (int j = 0; j < allowed_count; j++) {
            if (strcmp(line->keys[i], allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            strcpy(error, "ARG");
            return false;
        }
        for (int j = 0; j < i; j++) {
            if (strcmp(line->keys[i], line->keys[j]) == 0) {
                strcpy(error, "SYNTAX");
                return false;
            }
        }
    }
    error[0] = '\0';
    return true;
}
