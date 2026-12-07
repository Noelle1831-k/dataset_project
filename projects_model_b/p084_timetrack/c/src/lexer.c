#include "common.h"

#define TT_MAX_DIGITS 9

void lex_tokenize(char *line, TokenList *tokens) {
    char *piece = strtok(line, " \t\r\n\v\f");
    tokens->count = 0;
    tokens->overflow = false;
    while (piece != NULL) {
        if (tokens->count >= TT_MAX_TOKENS) {
            tokens->overflow = true;
        } else {
            tokens->items[tokens->count] = piece;
            tokens->count += 1;
        }
        piece = strtok(NULL, " \t\r\n\v\f");
    }
}

static bool lex_ascii_digits(const char *text) {
    if (*text == '\0') {
        return false;
    }
    for (const char *cursor = text; *cursor != '\0'; ++cursor) {
        if (*cursor < '0' || *cursor > '9') {
            return false;
        }
    }
    return true;
}

StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *value) {
    bool negative = text[0] == '-';
    const char *body = negative ? text + 1 : text;
    size_t length = strlen(body);
    if (!lex_ascii_digits(body) || length > TT_MAX_DIGITS) {
        return ST_BAD_ARG;
    }
    int64_t parsed = strtoll(text, NULL, 10);
    if (parsed < low || parsed > high) {
        return ST_RANGE;
    }
    *value = parsed;
    return ST_OK;
}

StatusCode lex_decode_ident(const char *text, char *output) {
    size_t length = strlen(text);
    if (length < 1 || length > TT_IDENT_MAX) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = text[index];
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!upper && !digit && ch != '_' && ch != '-') {
            return ST_BAD_ARG;
        }
    }
    strcpy(output, text);
    return ST_OK;
}

StatusCode lex_decode_category(const char *text, char *output) {
    size_t length = strlen(text);
    if (length < TT_CATEGORY_MIN || length > TT_CATEGORY_MAX) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        if (text[index] < 'A' || text[index] > 'Z') {
            return ST_BAD_ARG;
        }
    }
    strcpy(output, text);
    return ST_OK;
}

StatusCode lex_parse_options(char **tokens, int count, const char *const *allowed,
                             int allowed_count, OptionMap *options) {
    options->count = 0;
    for (int index = 0; index < count; ++index) {
        char *token = tokens[index];
        char *equal = strchr(token, '=');
        if (equal == NULL || strchr(equal + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        *equal = '\0';
        const char *key = token;
        const char *value = equal + 1;
        if (*value == '\0') {
            return ST_BAD_ARG;
        }
        bool recognized = false;
        for (int check = 0; check < allowed_count; ++check) {
            if (strcmp(key, allowed[check]) == 0) {
                recognized = true;
                break;
            }
        }
        if (!recognized) {
            return ST_BAD_ARG;
        }
        for (int check = 0; check < options->count; ++check) {
            if (strcmp(options->items[check].key, key) == 0) {
                return ST_BAD_ARG;
            }
        }
        if (options->count >= TT_MAX_OPTIONS) {
            return ST_SYNTAX;
        }
        options->items[options->count].key = key;
        options->items[options->count].value = value;
        options->count += 1;
    }
    return ST_OK;
}

const char *lex_option(const OptionMap *options, const char *key) {
    for (int index = 0; index < options->count; ++index) {
        if (strcmp(options->items[index].key, key) == 0) {
            return options->items[index].value;
        }
    }
    return NULL;
}

StatusCode lex_require_arity(int actual, int expected) {
    return actual == expected ? ST_OK : ST_SYNTAX;
}
