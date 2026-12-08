#include "common.h"

static bool lex_valid_token(const char *text) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    for (const char *cursor = text; *cursor != '\0'; ++cursor) {
        if (!isalnum((unsigned char)*cursor) && *cursor != '_' && *cursor != '-') {
            return false;
        }
    }
    return true;
}

static bool lex_valid_key(const char *text) {
    if (text == NULL || !islower((unsigned char)text[0])) {
        return false;
    }
    for (const char *cursor = text; *cursor != '\0'; ++cursor) {
        if (!islower((unsigned char)*cursor) && !isdigit((unsigned char)*cursor)
            && *cursor != '_') {
            return false;
        }
    }
    return true;
}

static bool lex_valid_command(const char *text) {
    if (!lex_valid_token(text)) {
        return false;
    }
    for (const char *cursor = text; *cursor != '\0'; ++cursor) {
        if (isalpha((unsigned char)*cursor) && !isupper((unsigned char)*cursor)) {
            return false;
        }
    }
    return true;
}

bool lex_blank(const char *line) {
    for (const char *cursor = line; *cursor != '\0'; ++cursor) {
        if (!isspace((unsigned char)*cursor)) {
            return false;
        }
    }
    return true;
}

bool lex_identifier(const char *text) {
    size_t length = text == NULL ? 0 : strlen(text);
    return length >= 1 && length <= MAX_ID && lex_valid_token(text);
}

StatusCode lex_tokenize(const char *line, ParsedLine *parsed) {
    char work[MAX_LINE];
    size_t length = strlen(line);
    if (length >= sizeof(work)) {
        return ST_SYNTAX;
    }
    memcpy(work, line, length + 1);
    memset(parsed, 0, sizeof(*parsed));
    char *token = strtok(work, " \t\r\n");
    if (token == NULL || !lex_valid_command(token) ||
        strlen(token) >= sizeof(parsed->command)) {
        return ST_SYNTAX;
    }
    strcpy(parsed->command, token);
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        const char *key = token;
        const char *value = equals + 1;
        if (!lex_valid_key(key) || !lex_valid_token(value) ||
            strlen(key) >= sizeof(parsed->pairs[0].key) ||
            strlen(value) >= sizeof(parsed->pairs[0].value)) {
            return ST_SYNTAX;
        }
        if (parsed->pair_count >= MAX_PAIRS) {
            return ST_BAD_ARG;
        }
        for (int index = 0; index < parsed->pair_count; ++index) {
            if (strcmp(parsed->pairs[index].key, key) == 0) {
                return ST_BAD_ARG;
            }
        }
        Pair *pair = &parsed->pairs[parsed->pair_count++];
        strcpy(pair->key, key);
        strcpy(pair->value, value);
    }
    return ST_OK;
}

const char *lex_get(const ParsedLine *parsed, const char *key) {
    for (int index = 0; index < parsed->pair_count; ++index) {
        if (strcmp(parsed->pairs[index].key, key) == 0) {
            return parsed->pairs[index].value;
        }
    }
    return NULL;
}

StatusCode lex_decode_int(const char *text, int64_t low, int64_t high,
                          int64_t *value) {
    if (text == NULL || *text == '\0') {
        return ST_BAD_ARG;
    }
    const char *cursor = text;
    bool negative = false;
    if (*cursor == '+' || *cursor == '-') {
        negative = *cursor == '-';
        ++cursor;
    }
    if (*cursor == '\0' || strlen(cursor) > 18) {
        return ST_BAD_ARG;
    }
    int64_t number = 0;
    for (; *cursor != '\0'; ++cursor) {
        if (!isdigit((unsigned char)*cursor)) {
            return ST_BAD_ARG;
        }
        number = number * 10 + (*cursor - '0');
    }
    if (negative) {
        number = -number;
    }
    if (number < low || number > high) {
        return ST_RANGE;
    }
    *value = number;
    return ST_OK;
}

StatusCode lex_decode_enum(const char *text, const char * const *allowed,
                           int count, char *out, size_t cap) {
    for (int index = 0; index < count; ++index) {
        if (text != NULL && strcmp(text, allowed[index]) == 0) {
            if (strlen(allowed[index]) >= cap) {
                return ST_BAD_ARG;
            }
            strcpy(out, allowed[index]);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_check_keys(const ParsedLine *parsed, const char * const *allowed,
                          int count) {
    for (int index = 0; index < parsed->pair_count; ++index) {
        bool found = false;
        for (int candidate = 0; candidate < count; ++candidate) {
            if (strcmp(parsed->pairs[index].key, allowed[candidate]) == 0) {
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

StatusCode lex_require_keys(const ParsedLine *parsed,
                            const char * const *required, int count) {
    for (int index = 0; index < count; ++index) {
        if (lex_get(parsed, required[index]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
