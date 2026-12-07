#include "common.h"

int lex_tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0' || count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

bool lex_parse_int(const char *text, int64_t *out) {
    const char *body = text;
    if (*body == '+' || *body == '-') {
        body++;
    }
    if (*body == '\0' || strlen(body) > 9) {
        return false;
    }
    for (const char *walk = body; *walk != '\0'; walk++) {
        if (!isdigit((unsigned char)*walk)) {
            return false;
        }
    }
    *out = strtoll(text, NULL, 10);
    return true;
}

bool lex_parse_id(const char *text, char *out, size_t cap) {
    size_t length = strlen(text);
    if (length == 0 || length > 16 || cap < length + 1) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        char folded = (char)tolower((unsigned char)text[i]);
        if (!isalnum((unsigned char)folded) && folded != '_') {
            return false;
        }
        out[i] = folded;
    }
    out[length] = '\0';
    return true;
}

bool lex_parse_enum(const char *text, const char *const *allowed, int count,
                    char *out, size_t cap) {
    char lower[32];
    size_t length = strlen(text);
    if (length == 0 || length >= sizeof(lower) || cap < length + 1) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        lower[i] = (char)tolower((unsigned char)text[i]);
    }
    lower[length] = '\0';
    for (int i = 0; i < count; i++) {
        if (strcmp(lower, allowed[i]) == 0) {
            strcpy(out, lower);
            return true;
        }
    }
    return false;
}

bool lex_parse_name(const char *text, char *out, size_t cap) {
    size_t length = strlen(text);
    if (length == 0 || length > 24 || cap < length + 1) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        char ch = text[i];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    strcpy(out, text);
    return true;
}

bool lex_in_range(int64_t value, int64_t low, int64_t high) {
    return value >= low && value <= high;
}
