#include "app.h"

void copy_word(char *dst, size_t cap, const char *src) {
    size_t i = 0;
    if (cap == 0) {
        return;
    }
    while (src[i] != '\0' && i + 1 < cap) {
        dst[i] = src[i];
        i += 1;
    }
    dst[i] = '\0';
}

void out_reset(Out *out) {
    out->count = 0;
}

void out_line(Out *out, const char *text) {
    if (out->count >= OUT_MAX) {
        return;
    }
    copy_word(out->line[out->count], OUT_WIDTH, text);
    out->count += 1;
}

int tokenize(const char *line, Tokens *tokens) {
    int index = 0;
    int used = 0;
    tokens->count = 0;
    while (line[index] != '\0') {
        while (line[index] == ' ' || line[index] == '\t' ||
               line[index] == '\r' || line[index] == '\n') {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        int width = 0;
        while (line[index] != '\0' && line[index] != ' ' && line[index] != '\t' &&
               line[index] != '\r' && line[index] != '\n') {
            if (used < MAX_TOKENS && width < TOKEN_MAX - 1) {
                tokens->word[used][width] = line[index];
                width += 1;
            }
            index += 1;
        }
        if (used < MAX_TOKENS) {
            tokens->word[used][width] = '\0';
            used += 1;
        } else {
            break;
        }
    }
    tokens->count = used;
    return used;
}

int parse_integer(const char *text, int *out) {
    int index = 0;
    int sign = 1;
    int value = 0;
    if (text == NULL || text[0] == '\0' || (int)strlen(text) > INT_TEXT_MAX) {
        return 0;
    }
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        return 0;
    }
    if (text[index] == '\0') {
        return 0;
    }
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        index += 1;
    }
    *out = sign * value;
    return 1;
}

int in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

int parse_word(const char *text, int limit) {
    int index = 0;
    if (text == NULL || text[0] == '\0' || (int)strlen(text) > limit) {
        return 0;
    }
    while (text[index] != '\0') {
        char ch = text[index];
        int digit = ch >= '0' && ch <= '9';
        int upper = ch >= 'A' && ch <= 'Z';
        int lower = ch >= 'a' && ch <= 'z';
        if (!digit && !upper && !lower && ch != '_') {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int lookup(const char *const *table, int count, const char *word) {
    int i = 0;
    while (i < count) {
        if (strcmp(table[i], word) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int parse_count(const Tokens *tokens, int least, int most) {
    return tokens->count >= least && tokens->count <= most;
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
