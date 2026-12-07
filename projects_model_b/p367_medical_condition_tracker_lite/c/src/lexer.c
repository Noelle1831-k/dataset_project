#include "common.h"

static void copy_token(char *destination, const char *source, size_t length) {
    size_t usable = length < MAX_TOKEN_LEN - 1 ? length : MAX_TOKEN_LEN - 1;
    memcpy(destination, source, usable);
    destination[usable] = '\0';
}

ParsedLine *lex_tokenize(const char *raw, ParsedLine *out) {
    out->count = 0;
    out->overflow = false;
    out->command[0] = '\0';
    size_t index = 0;
    while (raw[index] != '\0') {
        while (raw[index] != '\0' && isspace((unsigned char)raw[index])) {
            index += 1;
        }
        size_t begin = index;
        while (raw[index] != '\0' && !isspace((unsigned char)raw[index])) {
            index += 1;
        }
        if (index == begin) {
            continue;
        }
        if (out->count >= MAX_TOKENS) {
            out->overflow = true;
            continue;
        }
        copy_token(out->tokens[out->count], raw + begin, index - begin);
        out->count += 1;
    }
    if (out->count > 0) {
        size_t length = strlen(out->tokens[0]);
        size_t limit = length < MAX_COMMAND_LEN - 1 ? length : MAX_COMMAND_LEN - 1;
        for (size_t pos = 0; pos < limit; ++pos) {
            out->command[pos] = (char)toupper((unsigned char)out->tokens[0][pos]);
        }
        out->command[limit] = '\0';
    }
    return out;
}

bool lex_parse_int(const char *token, int64_t *out) {
    size_t length = strlen(token);
    size_t start = token[0] == '-' ? 1 : 0;
    if (start >= length || length - start > 12) {
        return false;
    }
    for (size_t index = start; index < length; ++index) {
        if (!isdigit((unsigned char)token[index])) {
            return false;
        }
    }
    *out = (int64_t)strtoll(token, NULL, 10);
    return true;
}

bool lex_bounded_int(const char *token, int64_t low, int64_t high, int64_t *out) {
    int64_t value = 0;
    if (!lex_parse_int(token, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_valid_identifier(const char *token, size_t max_len) {
    size_t length = strlen(token);
    if (length == 0 || length > max_len) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        unsigned char ch = (unsigned char)token[index];
        if (!isalnum(ch) && ch != (unsigned char)'_' && ch != (unsigned char)'-') {
            return false;
        }
    }
    return true;
}

bool lex_expect_args(const ParsedLine *line, int count) {
    return !line->overflow && line->count == count + 1;
}

bool lex_equals_ci(const char *left, const char *right) {
    while (*left != '\0' && *right != '\0') {
        if (toupper((unsigned char)*left) != toupper((unsigned char)*right)) {
            return false;
        }
        left += 1;
        right += 1;
    }
    return *left == '\0' && *right == '\0';
}
