#include "common.h"

bool lex_split(const char *line, LexLine *out) {
    out->count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;
        if (out->count >= LEX_MAX_TOKENS) return false;
        size_t length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 >= LEX_TOKEN_CAP) return false;
            out->tok[out->count][length++] = *cursor++;
        }
        out->tok[out->count][length] = '\0';
        out->count++;
    }
    return true;
}

void lex_upper(char *text) {
    for (size_t index = 0; text[index] != '\0'; index++) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}

int64_t lex_parse_int(const char *text, int64_t low, int64_t high, bool *ok) {
    *ok = false;
    if (text == NULL || *text == '\0') return 0;
    size_t pos = 0;
    bool negative = false;
    if (text[pos] == '+' || text[pos] == '-') {
        negative = text[pos] == '-';
        pos++;
    }
    if (text[pos] == '\0') return 0;
    int64_t value = 0;
    for (; text[pos] != '\0'; pos++) {
        if (text[pos] < '0' || text[pos] > '9') return 0;
        int digit = text[pos] - '0';
        if (value > (INT64_MAX - digit) / 10) return 0;
        value = value * 10 + digit;
    }
    if (negative) value = -value;
    if (value < low || value > high) return 0;
    *ok = true;
    return value;
}

bool lex_parse_rollback(const LexLine *args, int64_t *out) {
    if (args->count == 0) {
        *out = 1;
        return true;
    }
    if (args->count != 1) return false;
    bool ok = false;
    int64_t value = lex_parse_int(args->tok[0], 1, 1000000, &ok);
    if (!ok) return false;
    *out = value;
    return true;
}

bool lex_parse_limit(const LexLine *args, int64_t *out, bool *has_value) {
    if (args->count == 0) {
        *out = 0;
        *has_value = false;
        return true;
    }
    if (args->count != 1) return false;
    bool ok = false;
    int64_t value = lex_parse_int(args->tok[0], 0, 1000000, &ok);
    if (!ok) return false;
    *out = value;
    *has_value = true;
    return true;
}
