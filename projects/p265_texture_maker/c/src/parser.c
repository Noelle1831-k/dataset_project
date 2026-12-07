#include "app.h"
#include <ctype.h>

int is_blank(const char *line) {
    int i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int split_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    int i = 0;
    while (line[i] != '\0' && count < max_tokens) {
        while (line[i] != '\0' && isspace((unsigned char)line[i])) {
            line[i] = '\0';
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        tokens[count] = &line[i];
        count += 1;
        while (line[i] != '\0' && !isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (line[i] != '\0') {
            line[i] = '\0';
            i += 1;
        }
    }
    return count;
}

int to_int(const char *tok, int *out) {
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    int i = 0;
    int sign = 1;
    if (tok[0] == '-' || tok[0] == '+') {
        if (tok[0] == '-') {
            sign = -1;
        }
        i = 1;
        if (tok[i] == '\0') {
            return 0;
        }
    }
    int digits = 0;
    long value = 0;
    while (tok[i] != '\0') {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        digits += 1;
        i += 1;
        if (value > 1000000000L) {
            return 0;
        }
    }
    if (digits == 0) {
        return 0;
    }
    *out = (int)(sign * value);
    return 1;
}

int int_arg(char **args, int argc, int pos, int *out) {
    if (pos < 0 || pos >= argc) {
        return 0;
    }
    return to_int(args[pos], out);
}

int in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

int valid_value(int value) {
    return in_range(value, 0, 255);
}

int valid_coord(int value, int limit) {
    return in_range(value, 0, limit - 1);
}

int valid_dim(int value) {
    return in_range(value, 1, MAX_DIM);
}

void upper_copy(const char *src, char *dst, int cap) {
    int i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        dst[i] = (char)toupper((unsigned char)src[i]);
        i += 1;
    }
    dst[i] = '\0';
}
