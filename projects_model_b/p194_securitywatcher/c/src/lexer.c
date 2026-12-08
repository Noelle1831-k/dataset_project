#include "common.h"

static bool lex_is_command(const char *text) {
    size_t index;
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    for (index = 0; text[index] != '\0'; ++index) {
        unsigned char byte = (unsigned char)text[index];
        if (!isalpha(byte) || !isupper(byte)) {
            return false;
        }
    }
    return true;
}

StatusCode lex_split_line(const char *line, TokenList *tokens,
                          const char **error) {
    char buffer[8192];
    char *cursor;
    tokens->count = 0;
    if (strlen(line) >= sizeof(buffer)) {
        *error = "BAD_SYNTAX";
        return ST_BAD_ARG;
    }
    strcpy(buffer, line);
    cursor = strtok(buffer, " \t\r\n");
    while (cursor != NULL) {
        if (tokens->count >= SW_MAX_TOKENS) {
            *error = "BAD_SYNTAX";
            return ST_BAD_ARG;
        }
        if (strlen(cursor) >= SW_MAX_TOKEN) {
            *error = "BAD_FIELD";
            return ST_BAD_ARG;
        }
        strcpy(tokens->items[tokens->count].text, cursor);
        tokens->count += 1;
        cursor = strtok(NULL, " \t\r\n");
    }
    if (tokens->count == 0 || !lex_is_command(tokens->items[0].text)) {
        *error = "BAD_SYNTAX";
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_parse_fields(const TokenList *tokens, int start,
                            FieldList *fields, const char *const allowed[],
                            size_t allowed_count, const char **error) {
    int index;
    size_t allowed_index;
    fields->count = 0;
    for (index = start; index < tokens->count; ++index) {
        const char *token = tokens->items[index].text;
        const char *equals = strchr(token, '=');
        const char *second;
        size_t key_length;
        size_t value_length;
        bool known = false;
        int prior;
        if (equals == NULL || equals == token) {
            *error = "BAD_FIELD";
            return ST_BAD_ARG;
        }
        second = strchr(equals + 1, '=');
        if (second != NULL || equals[1] == '\0') {
            *error = "BAD_FIELD";
            return ST_BAD_ARG;
        }
        key_length = (size_t)(equals - token);
        value_length = strlen(equals + 1);
        if (key_length >= 24 || value_length >= 48 || fields->count >= SW_MAX_FIELDS) {
            *error = "BAD_FIELD";
            return ST_BAD_ARG;
        }
        for (allowed_index = 0; allowed_index < allowed_count; ++allowed_index) {
            if (strncmp(token, allowed[allowed_index], key_length) == 0 &&
                strlen(allowed[allowed_index]) == key_length) {
                known = true;
                break;
            }
        }
        if (!known) {
            *error = "BAD_FIELD";
            return ST_BAD_ARG;
        }
        for (prior = 0; prior < fields->count; ++prior) {
            if (strlen(fields->items[prior].key) == key_length &&
                strncmp(fields->items[prior].key, token, key_length) == 0) {
                *error = "DUP_FIELD";
                return ST_BAD_ARG;
            }
        }
        strncpy(fields->items[fields->count].key, token, key_length);
        fields->items[fields->count].key[key_length] = '\0';
        strcpy(fields->items[fields->count].value, equals + 1);
        fields->count += 1;
    }
    return ST_OK;
}

const char *lex_field(const FieldList *fields, const char *key) {
    int index;
    for (index = 0; index < fields->count; ++index) {
        if (strcmp(fields->items[index].key, key) == 0) {
            return fields->items[index].value;
        }
    }
    return NULL;
}

StatusCode lex_parse_integer(const char *text, int low, int high, int *value,
                             const char **error) {
    size_t start = 0;
    size_t index;
    size_t digit_count;
    bool negative = false;
    int number = 0;
    if (text == NULL || text[0] == '\0') {
        *error = "BAD_INT";
        return ST_BAD_ARG;
    }
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (text[start] == '\0') {
        *error = "BAD_INT";
        return ST_BAD_ARG;
    }
    digit_count = strlen(text) - start;
    for (index = start; text[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)text[index])) {
            *error = "BAD_INT";
            return ST_BAD_ARG;
        }
    }
    if (digit_count > 12) {
        *error = "OUT_OF_RANGE";
        return ST_BAD_ARG;
    }
    for (index = start; text[index] != '\0'; ++index) {
        number = number * 10 + (text[index] - '0');
    }
    if (negative) {
        number = -number;
    }
    if (number < low || number > high) {
        *error = "OUT_OF_RANGE";
        return ST_BAD_ARG;
    }
    *value = number;
    return ST_OK;
}

StatusCode lex_parse_choice(const char *text, const char *const choices[],
                            size_t choice_count, const char **error) {
    size_t index;
    for (index = 0; index < choice_count; ++index) {
        if (text != NULL && strcmp(text, choices[index]) == 0) {
            return ST_OK;
        }
    }
    *error = "BAD_VALUE";
    return ST_BAD_ARG;
}
