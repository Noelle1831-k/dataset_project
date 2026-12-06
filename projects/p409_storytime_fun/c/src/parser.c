#include "app.h"

void copy_text(char *dst, size_t cap, const char *src) {
    if (cap == 0) {
        return;
    }
    size_t i = 0;
    while (i + 1 < cap && src[i] != '\0') {
        dst[i] = src[i];
        i += 1;
    }
    dst[i] = '\0';
}

static int is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

int tokenize(const char *line, char tokens[MAX_TOKENS][MAX_TOKEN_LEN]) {
    int count = 0;
    size_t i = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && is_space(line[i])) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        if (count >= MAX_TOKENS) {
            break;
        }
        int used = 0;
        while (line[i] != '\0' && !is_space(line[i])) {
            if (used + 1 < MAX_TOKEN_LEN) {
                tokens[count][used] = line[i];
                used += 1;
            }
            i += 1;
        }
        tokens[count][used] = '\0';
        count += 1;
    }
    return count;
}

int parse_int(const char *tok, int lo, int hi, int *out) {
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    size_t start = 0;
    if (tok[0] == '-') {
        start = 1;
    } else if (tok[0] == '+') {
        return 0;
    }
    if (tok[start] == '\0') {
        return 0;
    }
    size_t len = strlen(tok);
    for (size_t i = start; i < len; i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return 0;
        }
    }
    size_t first = start;
    while (first < len && tok[first] == '0') {
        first += 1;
    }
    if (len - first > 9) {
        return 0;
    }
    int value = 0;
    for (size_t i = first; i < len; i += 1) {
        value = value * 10 + (tok[i] - '0');
    }
    if (start == 1 && value != 0) {
        value = -value;
    }
    if (value < lo || value > hi) {
        return 0;
    }
    *out = value;
    return 1;
}

int valid_id(const char *tok) {
    if (tok == NULL) {
        return 0;
    }
    size_t len = strlen(tok);
    if (len == 0 || len > 12) {
        return 0;
    }
    if (tok[0] < 'a' || tok[0] > 'z') {
        return 0;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = tok[i];
        int ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return 0;
        }
    }
    return 1;
}

int valid_title(const char *tok) {
    if (tok == NULL) {
        return 0;
    }
    size_t len = strlen(tok);
    if (len == 0 || len > 24) {
        return 0;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = tok[i];
        int ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) {
            return 0;
        }
    }
    return 1;
}

int theme_weight(const char *theme, int *weight) {
    if (strcmp(theme, "forest") == 0) {
        *weight = 3;
        return 1;
    }
    if (strcmp(theme, "ocean") == 0) {
        *weight = 4;
        return 1;
    }
    if (strcmp(theme, "space") == 0) {
        *weight = 5;
        return 1;
    }
    if (strcmp(theme, "castle") == 0) {
        *weight = 6;
        return 1;
    }
    if (strcmp(theme, "city") == 0) {
        *weight = 2;
        return 1;
    }
    return 0;
}

int char_weight(const char *character, int *weight) {
    if (strcmp(character, "fox") == 0) {
        *weight = 2;
        return 1;
    }
    if (strcmp(character, "bear") == 0) {
        *weight = 3;
        return 1;
    }
    if (strcmp(character, "robot") == 0) {
        *weight = 4;
        return 1;
    }
    if (strcmp(character, "fairy") == 0) {
        *weight = 5;
        return 1;
    }
    if (strcmp(character, "dragon") == 0) {
        *weight = 6;
        return 1;
    }
    return 0;
}

int valid_theme(const char *tok) {
    int weight = 0;
    return tok != NULL && theme_weight(tok, &weight);
}

int valid_character(const char *tok) {
    int weight = 0;
    return tok != NULL && char_weight(tok, &weight);
}
