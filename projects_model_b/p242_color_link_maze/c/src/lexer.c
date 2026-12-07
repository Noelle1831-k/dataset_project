#include "common.h"

int lex_split(char *line, char **tokens, int cap) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < cap) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;
        tokens[count++] = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor++;
        if (*cursor != '\0') *cursor++ = '\0';
    }
    return count;
}

bool lex_int(const char *token, int64_t lo, int64_t hi, int64_t *out) {
    size_t len = strlen(token);
    if (len == 0 || len > 11) return false;
    size_t start = token[0] == '-' ? 1 : 0;
    if (start == len || len - start > 10) return false;
    int64_t value = 0;
    for (size_t i = start; i < len; i++) {
        if (!isdigit((unsigned char)token[i])) return false;
        value = value * 10 + (token[i] - '0');
    }
    if (start == 1) value = -value;
    if (value < lo || value > hi) return false;
    *out = value;
    return true;
}

bool lex_pos(const char *token, int *out) {
    int64_t value = 0;
    if (!lex_int(token, 0, MAX_DIM - 1, &value)) return false;
    *out = (int)value;
    return true;
}

bool lex_id(const char *token, int *out) {
    int64_t value = 0;
    if (!lex_int(token, 1, MAX_ID, &value)) return false;
    *out = (int)value;
    return true;
}

void lex_upper(char *out, const char *in, size_t cap) {
    size_t i = 0;
    while (i + 1 < cap && in[i] != '\0') {
        out[i] = (char)toupper((unsigned char)in[i]);
        i++;
    }
    out[i] = '\0';
}
