#include "app.h"

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\v' || ch == '\f';
}

static char to_upper_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return (char)(ch - 'a' + 'A');
    }
    return ch;
}

static int is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

int tokenize(char *line, char **toks, int max_toks) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_toks) {
            break;
        }
        toks[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int parse_int(const char *tok, long long *out) {
    const char *digits = tok;
    int negative = 0;
    long long value = 0;
    size_t len = 0;
    size_t i = 0;
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    if (tok[0] == '+' || tok[0] == '-') {
        negative = (tok[0] == '-');
        digits = tok + 1;
    }
    len = strlen(digits);
    if (len == 0 || len > MAX_DIGITS) {
        return 0;
    }
    while (i < len) {
        if (!is_digit_char(digits[i])) {
            return 0;
        }
        value = value * 10 + (digits[i] - '0');
        i += 1;
    }
    *out = negative ? -value : value;
    return 1;
}

int parse_id_token(const char *tok, char *out) {
    size_t len = 0;
    size_t i = 0;
    if (tok == NULL) {
        return 0;
    }
    len = strlen(tok);
    if (len == 0 || len > MAX_ID_LEN) {
        return 0;
    }
    while (i < len) {
        char ch = tok[i];
        int ok = is_digit_char(ch) || (ch >= 'a' && ch <= 'z') ||
                 (ch >= 'A' && ch <= 'Z') || ch == '_';
        if (!ok) {
            return 0;
        }
        out[i] = to_upper_char(ch);
        i += 1;
    }
    out[len] = '\0';
    return 1;
}

int parse_rule_token(const char *tok, const char *const *allowed, int count, char *out) {
    char probe[16];
    size_t len = 0;
    size_t i = 0;
    int k = 0;
    if (tok == NULL) {
        return 0;
    }
    len = strlen(tok);
    if (len == 0 || len >= sizeof(probe)) {
        return 0;
    }
    while (i < len) {
        probe[i] = to_upper_char(tok[i]);
        i += 1;
    }
    probe[len] = '\0';
    while (k < count) {
        if (strcmp(probe, allowed[k]) == 0) {
            strcpy(out, allowed[k]);
            return 1;
        }
        k += 1;
    }
    return 0;
}
