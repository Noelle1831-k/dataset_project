#include "app.h"

int tokenize_line(char *line, char *out[], int max_tokens) {
    int count = 0;
    char *tok = strtok(line, " \t\r\n");
    while (tok != NULL) {
        if (count >= max_tokens) {
            break;
        }
        out[count] = tok;
        count += 1;
        tok = strtok(NULL, " \t\r\n");
    }
    return count;
}

bool parse_int(const char *text, int *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int pos = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        pos = 1;
    }
    if (text[pos] == '\0') {
        return false;
    }
    long long value = 0;
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
        pos += 1;
    }
    *out = (int)(sign * value);
    return true;
}

bool parse_args(char *tokens[], int ntok, int count, int out[]) {
    if (ntok != count + 1) {
        return false;
    }
    for (int i = 1; i <= count; ++i) {
        if (!parse_int(tokens[i], &out[i - 1])) {
            return false;
        }
    }
    return true;
}

bool in_range(int value, int low, int high) {
    return low <= value && value <= high;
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
