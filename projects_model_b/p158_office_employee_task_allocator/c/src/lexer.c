#include "common.h"

const char *lex_status_text(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_SYNTAX: return "SYNTAX";
        case ST_UNKNOWN: return "UNKNOWN_CMD";
        case ST_MISSING: return "MISSING_ARG";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_RANGE: return "RANGE";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_CAPACITY: return "CAPACITY";
        case ST_SKILL: return "SKILL";
        case ST_STATE: return "STATE";
        case ST_BUSY: return "BUSY";
    }
    return "BAD_ARG";
}

const char *lex_get(const Fields *fields, const char *key) {
    for (int i = 0; i < fields->count; ++i) {
        if (strcmp(fields->items[i].key, key) == 0) {
            return fields->items[i].value;
        }
    }
    return NULL;
}

bool lex_has(const Fields *fields, const char *key) {
    return lex_get(fields, key) != NULL;
}

StatusCode lex_tokenize(const char *line, char tokens[][TOKEN_LEN], int *count) {
    *count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        size_t length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 >= TOKEN_LEN) {
                return ST_SYNTAX;
            }
            tokens[*count][length] = *cursor;
            length += 1;
            cursor += 1;
        }
        tokens[*count][length] = '\0';
        *count += 1;
        if (*count >= MAX_TOKENS) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}

StatusCode lex_parse_fields(char tokens[][TOKEN_LEN], int count, Fields *fields) {
    fields->count = 0;
    for (int index = 0; index < count; ++index) {
        char *equals = strchr(tokens[index], '=');
        if (equals == NULL || equals == tokens[index] || fields->count >= MAX_FIELDS) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        if (strlen(tokens[index]) >= KEY_LEN) {
            return ST_SYNTAX;
        }
        for (int seen = 0; seen < fields->count; ++seen) {
            if (strcmp(fields->items[seen].key, tokens[index]) == 0) {
                return ST_SYNTAX;
            }
        }
        (void)strcpy(fields->items[fields->count].key, tokens[index]);
        const char *value = equals + 1;
        if (strlen(value) >= TOKEN_LEN) {
            return ST_BAD_ARG;
        }
        (void)strcpy(fields->items[fields->count].value, value);
        fields->count += 1;
    }
    return ST_OK;
}

StatusCode lex_check_keys(const Fields *fields, const char *const *allowed, int count) {
    for (int index = 0; index < fields->count; ++index) {
        bool known = false;
        for (int slot = 0; slot < count; ++slot) {
            if (strcmp(fields->items[index].key, allowed[slot]) == 0) {
                known = true;
            }
        }
        if (!known) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}

StatusCode lex_int(const Fields *fields, const char *key, int64_t low, int64_t high,
                   int64_t *out) {
    const char *text = lex_get(fields, key);
    if (text == NULL) {
        return ST_MISSING;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (text[start] == '\0') {
        return ST_BAD_ARG;
    }
    for (size_t index = start; text[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)text[index])) {
            return ST_BAD_ARG;
        }
    }
    int64_t value = strtoll(text, NULL, 10);
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_int_opt(const Fields *fields, const char *key, int64_t low, int64_t high,
                       int64_t fallback, int64_t *out) {
    if (!lex_has(fields, key)) {
        *out = fallback;
        return ST_OK;
    }
    return lex_int(fields, key, low, high, out);
}

StatusCode lex_str(const Fields *fields, const char *key, size_t max_len,
                   const char **out) {
    const char *text = lex_get(fields, key);
    if (text == NULL) {
        return ST_MISSING;
    }
    size_t length = strlen(text);
    if (length == 0 || length > max_len) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        unsigned char ch = (unsigned char)text[index];
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return ST_BAD_ARG;
        }
    }
    *out = text;
    return ST_OK;
}

StatusCode lex_enum(const Fields *fields, const char *key, const char *const *choices,
                    int choice_count, const char *fallback, char *buffer,
                    size_t buffer_size, const char **out) {
    const char *text = lex_get(fields, key);
    const char *source = text != NULL ? text : fallback;
    size_t length = strlen(source);
    if (length == 0 || length >= buffer_size) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        buffer[index] = (char)toupper((unsigned char)source[index]);
    }
    buffer[length] = '\0';
    for (int index = 0; index < choice_count; ++index) {
        if (strcmp(buffer, choices[index]) == 0) {
            *out = buffer;
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}
