#include "app.h"

int tokenize_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *tok = strtok(line, " \t\r\n");
    while (tok != NULL) {
        if (count < max_tokens) {
            tokens[count] = tok;
            count++;
        }
        tok = strtok(NULL, " \t\r\n");
    }
    return count;
}

bool is_digit_token(const char *tok) {
    size_t length = strlen(tok);
    size_t start = 0;
    size_t i = 0;
    if (length == 0 || length > 12) {
        return false;
    }
    if (tok[0] == '-' || tok[0] == '+') {
        start = 1;
    }
    if (start >= length) {
        return false;
    }
    for (i = start; i < length; i++) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    return true;
}

bool parse_range(const char *tok, long long lo, long long hi, long long *out) {
    long long value = 0;
    size_t start = 0;
    size_t i = 0;
    bool negative = false;
    if (!is_digit_token(tok)) {
        return false;
    }
    if (tok[0] == '-' || tok[0] == '+') {
        negative = tok[0] == '-';
        start = 1;
    }
    for (i = start; tok[i] != '\0'; i++) {
        value = value * 10 + (long long)(tok[i] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < lo || value > hi) {
        return false;
    }
    *out = value;
    return true;
}

bool parse_id(const char *tok, int *out) {
    long long value = 0;
    if (!parse_range(tok, 1, 9999, &value)) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool parse_frame(const char *tok, long long *out) {
    return parse_range(tok, 0, 100000, out);
}

bool parse_coord(const char *tok, long long *out) {
    return parse_range(tok, -1000000, 1000000, out);
}

bool valid_name(const char *tok) {
    size_t length = strlen(tok);
    size_t i = 0;
    if (length == 0 || length > 24) {
        return false;
    }
    if (tok[0] < 'a' || tok[0] > 'z') {
        return false;
    }
    for (i = 1; i < length; i++) {
        char ch = tok[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        bool extra = ch == '_' || ch == '-';
        if (!lower && !digit && !extra) {
            return false;
        }
    }
    return true;
}

int kind_code(const char *tok) {
    const char *kinds[4] = {"char", "prop", "scene", "fx"};
    int i = 0;
    for (i = 0; i < 4; i++) {
        if (strcmp(tok, kinds[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int ease_code(const char *tok) {
    const char *eases[3] = {"linear", "easein", "easeout"};
    int i = 0;
    for (i = 0; i < 3; i++) {
        if (strcmp(tok, eases[i]) == 0) {
            return i;
        }
    }
    return -1;
}

long long trunc_div(long long num, long long den) {
    if (num >= 0) {
        return num / den;
    }
    return -((-num) / den);
}
