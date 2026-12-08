#include "common.h"

int lex_parse_line(const char *line, ParsedLine *out) {
    memset(out, 0, sizeof(*out));
    const char *cursor = line;
    char token[128];
    bool first = true;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;
        size_t length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 >= sizeof(token)) {
                strcpy(out->error, "SYNTAX");
                return 1;
            }
            token[length++] = *cursor++;
        }
        token[length] = '\0';
        if (first) {
            if (length >= sizeof(out->cmd)) {
                strcpy(out->error, "SYNTAX");
                return 1;
            }
            strcpy(out->cmd, token);
            first = false;
            continue;
        }
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            strcpy(out->error, "SYNTAX");
            return 1;
        }
        *equals = '\0';
        if (strlen(token) >= sizeof(out->pairs[0].key) ||
            strlen(equals + 1) >= sizeof(out->pairs[0].value) ||
            out->pair_count >= (int)(sizeof(out->pairs) / sizeof(out->pairs[0]))) {
            strcpy(out->error, "SYNTAX");
            return 1;
        }
        for (int index = 0; index < out->pair_count; ++index) {
            if (strcmp(out->pairs[index].key, token) == 0) {
                strcpy(out->error, "SYNTAX");
                return 1;
            }
        }
        strcpy(out->pairs[out->pair_count].key, token);
        strcpy(out->pairs[out->pair_count].value, equals + 1);
        out->pair_count++;
    }
    return 1;
}

int lex_parse_int(const char *text, int64_t lo, int64_t hi, int64_t *out, char *error) {
    size_t index = 0;
    bool negative = false;
    if (text[index] == '+' || text[index] == '-') {
        negative = text[index] == '-';
        index++;
    }
    if (text[index] == '\0') {
        strcpy(error, "ARG");
        return 0;
    }
    int64_t number = 0;
    bool huge = false;
    while (text[index] != '\0') {
        char ch = text[index++];
        if (!isdigit((unsigned char)ch)) {
            strcpy(error, "ARG");
            return 0;
        }
        if (number > 1000000000LL) {
            huge = true;
        } else {
            number = number * 10 + (ch - '0');
        }
    }
    if (huge) {
        strcpy(error, "RANGE");
        return 0;
    }
    if (negative) number = -number;
    if (number < lo || number > hi) {
        strcpy(error, "RANGE");
        return 0;
    }
    *out = number;
    return 1;
}

int lex_valid_tag(const char *text, size_t limit) {
    size_t length = strlen(text);
    if (length == 0 || length > limit) return 0;
    for (size_t index = 0; index < length; ++index) {
        if (!isalnum((unsigned char)text[index]) && text[index] != '_') return 0;
    }
    return 1;
}

const char *lex_pair(const ParsedLine *line, const char *key) {
    for (int index = 0; index < line->pair_count; ++index) {
        if (strcmp(line->pairs[index].key, key) == 0) return line->pairs[index].value;
    }
    return NULL;
}

const char *lex_require(const ParsedLine *line, const char *const *keys, int count) {
    for (int index = 0; index < count; ++index) {
        if (lex_pair(line, keys[index]) == NULL) return "ARG";
    }
    return NULL;
}

const char *lex_only(const ParsedLine *line, const char *const *keys, int count) {
    for (int pair = 0; pair < line->pair_count; ++pair) {
        bool allowed = false;
        for (int index = 0; index < count; ++index) {
            if (strcmp(line->pairs[pair].key, keys[index]) == 0) {
                allowed = true;
                break;
            }
        }
        if (!allowed) return "ARG";
    }
    return NULL;
}
