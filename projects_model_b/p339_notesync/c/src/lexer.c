#include "common.h"

const char *err_name(ErrorCode code) {
    switch (code) {
    case ERR_SYNTAX: return "SYNTAX";
    case ERR_TYPE: return "TYPE";
    case ERR_ARG: return "ARG";
    case ERR_RANGE: return "RANGE";
    case ERR_EXISTS: return "EXISTS";
    case ERR_NOT_FOUND: return "NOT_FOUND";
    case ERR_STATE: return "STATE";
    default: return "STATE";
    }
}

int lex_tokenize(const char *raw, Line *line) {
    const char *start = raw;
    size_t length;
    char *copy;
    char *token;
    memset(line, 0, sizeof(*line));
    while (*start != '\0' && isspace((unsigned char)*start)) {
        ++start;
    }
    if (*start == '\0') {
        return 0;
    }
    length = strlen(start);
    copy = (char *)malloc(length + 1);
    if (copy == NULL) {
        return -1;
    }
    memcpy(copy, start, length + 1);
    token = strtok(copy, " \t\r\n\v\f");
    if (token == NULL) {
        free(copy);
        return 0;
    }
    if (strlen(token) >= LABEL_LEN) {
        line->overflow = 1;
    }
    snprintf(line->command, sizeof(line->command), "%s", token);
    for (size_t index = 0; line->command[index] != '\0'; ++index) {
        line->command[index] = (char)toupper((unsigned char)line->command[index]);
    }
    line->tokens = (char **)malloc(MAX_TOKENS * sizeof(char *));
    if (line->tokens == NULL) {
        free(copy);
        return -1;
    }
    while ((token = strtok(NULL, " \t\r\n\v\f")) != NULL) {
        size_t token_len = strlen(token);
        if (line->count >= MAX_TOKENS || token_len == 0) {
            line->overflow = 1;
            continue;
        }
        line->tokens[line->count] = (char *)malloc(token_len + 1);
        if (line->tokens[line->count] == NULL) {
            line->overflow = 1;
            break;
        }
        memcpy(line->tokens[line->count], token, token_len + 1);
        line->count += 1;
    }
    free(copy);
    return 1;
}

void lex_free_line(Line *line) {
    if (line->tokens != NULL) {
        for (size_t index = 0; index < line->count; ++index) {
            free(line->tokens[index]);
        }
        free(line->tokens);
    }
    memset(line, 0, sizeof(*line));
}

ErrorCode lex_parse_identifier(const char *text, char *out, size_t cap) {
    size_t length = strlen(text);
    if (length == 0 || length >= ID_LEN || length >= cap) {
        return ERR_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        unsigned char character = (unsigned char)text[index];
        if (!(isalnum(character) || character == '_' ||
              character == '-' || character == '.')) {
            return ERR_ARG;
        }
    }
    memcpy(out, text, length + 1);
    return ERR_NONE;
}

ErrorCode lex_parse_integer(const char *text, int64_t low, int64_t high,
                            int64_t *out) {
    size_t index = 0;
    uint64_t magnitude = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (text[index] == '\0') {
        return ERR_TYPE;
    }
    for (; text[index] != '\0'; ++index) {
        unsigned char character = (unsigned char)text[index];
        if (!isdigit(character)) {
            return ERR_TYPE;
        }
        if (magnitude > 100000000000000000ULL) {
            return ERR_RANGE;
        }
        magnitude = magnitude * 10U + (uint64_t)(character - '0');
    }
    int64_t value = negative ? -(int64_t)magnitude : (int64_t)magnitude;
    if (value < low || value > high) {
        return ERR_RANGE;
    }
    *out = value;
    return ERR_NONE;
}

ErrorCode lex_split_option(const char *token, char *key, size_t key_cap,
                           char *value, size_t value_cap) {
    const char *equals = strchr(token, '=');
    size_t key_len;
    size_t value_len;
    if (equals == NULL || equals == token || strchr(equals + 1, '=') != NULL) {
        return ERR_SYNTAX;
    }
    key_len = (size_t)(equals - token);
    value_len = strlen(equals + 1);
    if (key_len == 0 || value_len == 0 || key_len >= key_cap ||
        value_len >= value_cap) {
        return ERR_SYNTAX;
    }
    for (size_t index = 0; index < key_len; ++index) {
        key[index] = (char)tolower((unsigned char)token[index]);
    }
    key[key_len] = '\0';
    memcpy(value, equals + 1, value_len + 1);
    return ERR_NONE;
}

ErrorCode lex_arity(size_t actual, size_t expected) {
    return actual == expected ? ERR_NONE : ERR_ARG;
}
