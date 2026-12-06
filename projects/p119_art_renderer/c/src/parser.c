#include "app.h"

static int is_space(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r') {
        return 1;
    }
    return ch == '\n' || ch == '\v' || ch == '\f';
}

int tokenize_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0' || count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int is_ascii_alnum(char ch) {
    if (ch >= '0' && ch <= '9') {
        return 1;
    }
    if (ch >= 'a' && ch <= 'z') {
        return 1;
    }
    return ch >= 'A' && ch <= 'Z';
}

int is_valid_id(const char *tok) {
    size_t length = 0;
    size_t index = 0;
    if (tok == NULL) {
        return 0;
    }
    length = strlen(tok);
    if (length == 0 || length > MAX_ID_LEN) {
        return 0;
    }
    if (!is_ascii_alnum(tok[0])) {
        return 0;
    }
    for (index = 0; index < length; index += 1) {
        char ch = tok[index];
        if (is_ascii_alnum(ch)) {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return 0;
    }
    return 1;
}

int parse_int(const char *tok, int *value) {
    const char *body = NULL;
    size_t length = 0;
    size_t index = 0;
    int negative = 0;
    int parsed = 0;
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    body = tok;
    if (tok[0] == '-') {
        negative = 1;
        body = tok + 1;
    }
    length = strlen(body);
    if (length == 0 || length > 9) {
        return 0;
    }
    for (index = 0; index < length; index += 1) {
        char ch = body[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        parsed = parsed * 10 + (ch - '0');
    }
    *value = negative ? -parsed : parsed;
    return 1;
}

const char *parse_in_range(const char *tok, int low, int high, int *value) {
    int parsed = 0;
    if (!parse_int(tok, &parsed)) {
        return "SYNTAX";
    }
    if (parsed < low || parsed > high) {
        return "RANGE";
    }
    *value = parsed;
    return NULL;
}

static char upper_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return (char)(ch - 32);
    }
    return ch;
}

void uppercase_copy(const char *src, char *dst, size_t cap) {
    size_t index = 0;
    if (cap == 0) {
        return;
    }
    while (src[index] != '\0' && index + 1 < cap) {
        dst[index] = upper_char(src[index]);
        index += 1;
    }
    dst[index] = '\0';
}

int streq_ci(const char *a, const char *b) {
    size_t index = 0;
    if (a == NULL || b == NULL) {
        return 0;
    }
    while (a[index] != '\0' && b[index] != '\0') {
        if (upper_char(a[index]) != upper_char(b[index])) {
            return 0;
        }
        index += 1;
    }
    return a[index] == '\0' && b[index] == '\0';
}

const char *match_enum(const char *tok, const char *const *allowed, int count) {
    int index = 0;
    for (index = 0; index < count; index += 1) {
        if (streq_ci(tok, allowed[index])) {
            return allowed[index];
        }
    }
    return NULL;
}

int trunc_div(int numerator, int denominator) {
    if (denominator == 0) {
        return 0;
    }
    if (numerator < 0) {
        return -((-numerator) / denominator);
    }
    return numerator / denominator;
}

int clamp_int(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
