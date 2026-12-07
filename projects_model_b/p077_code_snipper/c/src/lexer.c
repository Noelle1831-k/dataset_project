#include "common.h"

const char *status_code(StatusCode status) {
    switch (status) {
    case ST_BAD_ARG:
        return "BAD_ARG";
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_BAD_LANG:
        return "BAD_LANG";
    case ST_BAD_TAGS:
        return "BAD_TAGS";
    case ST_DUP_ID:
        return "DUP_ID";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_EMPTY:
        return "EMPTY";
    case ST_BAD_CMD:
        return "BAD_CMD";
    case ST_CAPACITY:
        return "CAPACITY";
    default:
        return "OK";
    }
}

char *lex_trim(char *text) {
    size_t length = strlen(text);
    while (length > 0 && isspace((unsigned char)text[length - 1])) {
        text[--length] = '\0';
    }
    char *first = text;
    while (*first != '\0' && isspace((unsigned char)*first)) {
        ++first;
    }
    if (first != text) {
        memmove(text, first, strlen(first) + 1);
    }
    return text;
}

StatusCode lex_int(const char *text, int64_t minimum, int64_t maximum, int64_t *out) {
    if (text == NULL || *text == '\0') {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    const char *cursor = text;
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) {
            return ST_BAD_ARG;
        }
        const int digit = *cursor - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return ST_BAD_ARG;
        }
        value = value * 10 + digit;
        ++cursor;
    }
    if (value < minimum || value > maximum) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_parse(const char *line, ParsedLine *out) {
    char tokens[LEX_MAX_TOKENS][LEX_TOKEN_MAX];
    int token_count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        if (token_count >= LEX_MAX_TOKENS) {
            return ST_SYNTAX;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length >= LEX_TOKEN_MAX - 1) {
                return ST_SYNTAX;
            }
            tokens[token_count][length++] = *cursor++;
        }
        tokens[token_count][length] = '\0';
        ++token_count;
    }
    if (token_count == 0) {
        return ST_EMPTY;
    }
    if (strchr(tokens[0], '=') != NULL || strlen(tokens[0]) > LEX_KEY_MAX) {
        return ST_SYNTAX;
    }
    memset(out, 0, sizeof(*out));
    memcpy(out->command, tokens[0], strlen(tokens[0]) + 1);
    for (int index = 1; index < token_count; ++index) {
        if (out->fields.count >= LEX_MAX_FIELDS) {
            return ST_SYNTAX;
        }
        const char *equals = strchr(tokens[index], '=');
        if (equals == NULL) {
            return ST_SYNTAX;
        }
        const ptrdiff_t key_length = equals - tokens[index];
        const char *value = equals + 1;
        if (key_length <= 0 || key_length > LEX_KEY_MAX || strlen(value) > LEX_VALUE_MAX) {
            return ST_SYNTAX;
        }
        for (int prior = 0; prior < out->fields.count; ++prior) {
            if ((size_t)key_length == strlen(out->fields.items[prior].key) &&
                strncmp(tokens[index], out->fields.items[prior].key, (size_t)key_length) == 0) {
                return ST_SYNTAX;
            }
        }
        Field *field = &out->fields.items[out->fields.count];
        memcpy(field->key, tokens[index], (size_t)key_length);
        field->key[key_length] = '\0';
        memcpy(field->value, value, strlen(value) + 1);
        out->fields.count += 1;
    }
    return ST_OK;
}

const char *lex_get(const Fields *fields, const char *key) {
    for (int index = 0; index < fields->count; ++index) {
        if (strcmp(fields->items[index].key, key) == 0) {
            return fields->items[index].value;
        }
    }
    return NULL;
}

bool lex_has(const Fields *fields, const char *key) {
    return lex_get(fields, key) != NULL;
}

StatusCode lex_reject_unknown(const Fields *fields, const char *const allowed[], int count) {
    for (int index = 0; index < fields->count; ++index) {
        bool known = false;
        for (int slot = 0; slot < count; ++slot) {
            if (strcmp(fields->items[index].key, allowed[slot]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_require(const Fields *fields, const char *const required[], int count) {
    for (int index = 0; index < count; ++index) {
        if (!lex_has(fields, required[index])) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_must_int(const Fields *fields, const char *key, int64_t minimum,
                        int64_t maximum, int64_t *out) {
    const char *text = lex_get(fields, key);
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    return lex_int(text, minimum, maximum, out);
}
