#include "app.h"

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

int tokenize(const char *line, char tokens[][MAX_RAW_LEN], int max_tokens) {
    int count = 0;
    size_t i = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && is_space_char(line[i])) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        size_t len = 0;
        int overlong = 0;
        while (line[i] != '\0' && !is_space_char(line[i])) {
            if (len + 1 < (size_t)MAX_RAW_LEN) {
                tokens[count][len] = line[i];
                len += 1;
            } else {
                overlong = 1;
            }
            i += 1;
        }
        if (overlong) {
            tokens[count][0] = '\0';
        } else {
            tokens[count][len] = '\0';
        }
        count += 1;
        if (count >= max_tokens) {
            break;
        }
    }
    return count;
}

void upper_copy(const char *src, char *dst, size_t cap) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            dst[i] = (char)(ch - 32);
        } else {
            dst[i] = ch;
        }
        i += 1;
    }
    dst[i] = '\0';
}

int valid_id(const char *tok) {
    size_t len = strlen(tok);
    if (len < 1 || len > (size_t)MAX_ID_LEN) {
        return 0;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = tok[i];
        int letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) {
            return 0;
        }
    }
    return 1;
}

int valid_token(const char *tok) {
    size_t len = strlen(tok);
    if (len < 1 || len > (size_t)MAX_TOKEN_LEN) {
        return 0;
    }
    for (size_t i = 0; i < len; i += 1) {
        int code = (int)(unsigned char)tok[i];
        if (code < 33 || code > 126) {
            return 0;
        }
    }
    return 1;
}

int parse_uint(const char *tok, int lo, int hi, int *out) {
    size_t len = strlen(tok);
    if (len < 1 || len > 9) {
        return 0;
    }
    int value = 0;
    for (size_t i = 0; i < len; i += 1) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > hi) {
            return 0;
        }
    }
    if (value < lo) {
        return 0;
    }
    *out = value;
    return 1;
}

int kind_weight(const char *kind) {
    if (strcmp(kind, "text") == 0) {
        return 1;
    }
    if (strcmp(kind, "highlight") == 0) {
        return 3;
    }
    if (strcmp(kind, "audio") == 0) {
        return 5;
    }
    if (strcmp(kind, "image") == 0) {
        return 2;
    }
    return -1;
}

int note_score(int chapter, const char *kind, int words) {
    int weight = kind_weight(kind);
    if (weight < 0) {
        return -1;
    }
    return words * weight + chapter * 10;
}
