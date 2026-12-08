#include "common.h"

bool lex_parse_line(const char *line, ParsedLine *out) {
    const char *cursor = line;
    int count = 0;
    out->count = 0;
    for (;;) {
        size_t skip = strspn(cursor, " \t\r\n");
        cursor += skip;
        if (*cursor == '\0') {
            break;
        }
        size_t length = strcspn(cursor, " \t\r\n");
        if (count >= MAX_TOKENS || length >= TOKEN_CAP) {
            return false;
        }
        memcpy(out->tokens[count], cursor, length);
        out->tokens[count][length] = '\0';
        count++;
        cursor += length;
    }
    out->count = count;
    return count > 0;
}

bool lex_i64(const char *raw, int64_t *value) {
    if (raw == NULL || *raw == '\0') {
        return false;
    }
    const char *cursor = raw;
    bool negative = false;
    if (*cursor == '+' || *cursor == '-') {
        negative = *cursor == '-';
        cursor++;
    }
    if (*cursor == '\0') {
        return false;
    }
    uint64_t magnitude = 0;
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) {
            return false;
        }
        uint64_t digit = (uint64_t)(*cursor - '0');
        if (magnitude > ((uint64_t)INT64_MAX - digit) / 10U) {
            return false;
        }
        magnitude = magnitude * 10U + digit;
        cursor++;
    }
    int64_t signed_value = (int64_t)magnitude;
    *value = negative ? -signed_value : signed_value;
    return true;
}

void lex_upper(char *token) {
    while (*token != '\0') {
        *token = (char)toupper((unsigned char)*token);
        token++;
    }
}

bool lex_valid_id(const char *raw) {
    if (raw == NULL) {
        return false;
    }
    size_t length = strlen(raw);
    if (length == 0 || length > 16) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = raw[index];
        if ((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}
