#include "app.h"

void out_clear(char *out) {
    out[0] = '\0';
}

void out_append(char *out, const char *text) {
    size_t have = strlen(out);
    size_t add = strlen(text);
    if (have + add >= (size_t)OUT_CAP) {
        return;
    }
    memcpy(out + have, text, add + 1);
}

void out_append_int(char *out, int value) {
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%d", value);
    out_append(out, buffer);
}

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

void split_line(const char *line, Tokens *tokens) {
    int n = (int)strlen(line);
    int i = 0;
    tokens->count = 0;
    while (i < n) {
        while (i < n && is_space_char(line[i])) {
            i += 1;
        }
        if (i >= n) {
            break;
        }
        int start = i;
        while (i < n && !is_space_char(line[i])) {
            i += 1;
        }
        if (tokens->count < MAX_TOKENS) {
            int len = i - start;
            if (len >= MAX_TOKEN_LEN) {
                len = MAX_TOKEN_LEN - 1;
            }
            memcpy(tokens->items[tokens->count], line + start, len);
            tokens->items[tokens->count][len] = '\0';
            tokens->count += 1;
        }
    }
}

int parse_int_token(const char *token, int *value) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    int start = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (token[start] == '\0') {
        return 0;
    }
    long long acc = 0;
    int i = start;
    while (token[i] != '\0') {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > 2000000000LL) {
            return 0;
        }
        i += 1;
    }
    *value = (int)(negative ? -acc : acc);
    return 1;
}

int parse_pair(const Tokens *tokens, int *a, int *b) {
    if (tokens->count != 2) {
        return 0;
    }
    if (!parse_int_token(tokens->items[0], a)) {
        return 0;
    }
    if (!parse_int_token(tokens->items[1], b)) {
        return 0;
    }
    return 1;
}

int parse_dir(const char *token, int *dr, int *dc) {
    if (strcmp(token, "U") == 0) {
        *dr = -1;
        *dc = 0;
        return 1;
    }
    if (strcmp(token, "D") == 0) {
        *dr = 1;
        *dc = 0;
        return 1;
    }
    if (strcmp(token, "L") == 0) {
        *dr = 0;
        *dc = -1;
        return 1;
    }
    if (strcmp(token, "R") == 0) {
        *dr = 0;
        *dc = 1;
        return 1;
    }
    return 0;
}

int parse_cell_type(const char *token) {
    if (strcmp(token, "open") == 0) {
        return CELL_OPEN;
    }
    if (strcmp(token, "wall") == 0) {
        return CELL_WALL;
    }
    if (strcmp(token, "star") == 0) {
        return CELL_STAR;
    }
    if (strcmp(token, "exit") == 0) {
        return CELL_EXIT;
    }
    return -1;
}
