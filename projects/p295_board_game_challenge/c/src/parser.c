#include "app.h"

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
           ch == '\f' || ch == '\v';
}

int tokenize(const char *line, char (*tokens)[MAX_TOKEN], int max_tokens) {
    int count = 0;
    int i = 0;
    if (line == NULL || max_tokens <= 0) {
        return 0;
    }
    while (line[i] != '\0') {
        while (line[i] != '\0' && is_space_char(line[i])) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        int start = i;
        while (line[i] != '\0' && !is_space_char(line[i])) {
            i += 1;
        }
        if (count >= max_tokens) {
            break;
        }
        int span = i - start;
        if (span > MAX_TOKEN - 1) {
            span = MAX_TOKEN - 1;
        }
        memcpy(tokens[count], line + start, (size_t)span);
        tokens[count][span] = '\0';
        count += 1;
    }
    return count;
}

bool parse_int(const char *text, int *out) {
    if (text == NULL || out == NULL) {
        return false;
    }
    int index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    size_t digits = strlen(text) - (size_t)index;
    if (digits > 9) {
        return false;
    }
    long long value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
        index += 1;
    }
    *out = (int)(negative ? -value : value);
    return true;
}

int parse_args(char (*tokens)[MAX_TOKEN], int count, int expected, int *out) {
    if (count != expected) {
        return 0;
    }
    for (int i = 0; i < expected; i += 1) {
        if (!parse_int(tokens[i], &out[i])) {
            return 0;
        }
    }
    return 1;
}

void verb_of(char (*tokens)[MAX_TOKEN], int count, char *out, size_t cap) {
    if (cap == 0) {
        return;
    }
    if (count <= 0) {
        out[0] = '\0';
        return;
    }
    size_t i = 0;
    while (tokens[0][i] != '\0' && i + 1 < cap) {
        char ch = tokens[0][i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        out[i] = ch;
        i += 1;
    }
    out[i] = '\0';
}

bool in_board(int rows, int cols, int r, int c) {
    if (rows <= 0 || cols <= 0) {
        return false;
    }
    if (r < 0 || c < 0) {
        return false;
    }
    if (r >= rows || c >= cols) {
        return false;
    }
    return true;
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

bool valid_dimension(int value, int maximum) {
    return value >= MIN_DIM && value <= maximum;
}

bool valid_value(int value) {
    return value >= MIN_VALUE && value <= MAX_VALUE;
}
