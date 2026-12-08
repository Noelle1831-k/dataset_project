#include "common.h"

int lex_tokenize(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor) != 0) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && isspace((unsigned char)*cursor) == 0) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool lex_ident(const char *token) {
    if (token == NULL) {
        return false;
    }
    size_t len = strlen(token);
    if (len == 0 || len > MAX_IDENT) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = token[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_uint(const char *token, int64_t *out) {
    if (token == NULL) {
        return false;
    }
    size_t len = strlen(token);
    if (len == 0 || len > 9) {
        return false;
    }
    int64_t value = 0;
    for (size_t i = 0; i < len; i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (int64_t)(ch - '0');
    }
    *out = value;
    return true;
}

bool lex_bounded(const char *token, int64_t low, int64_t high, int64_t *out) {
    int64_t value = 0;
    if (!lex_uint(token, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_colour(const char *token, int *out) {
    int64_t value = 0;
    if (!lex_bounded(token, 0, 255, &value)) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool lex_mode(const char *token, int *out) {
    if (token == NULL) {
        return false;
    }
    if (strcmp(token, "LUMA") == 0) {
        *out = MODE_LUMA;
        return true;
    }
    if (strcmp(token, "RGB") == 0) {
        *out = MODE_RGB;
        return true;
    }
    if (strcmp(token, "MIX") == 0) {
        *out = MODE_MIX;
        return true;
    }
    return false;
}

bool lex_tile_args(char *const *args, int nargs, int *r, int *g, int *b,
                   int64_t *stock) {
    if (nargs != 4) {
        return false;
    }
    if (!lex_colour(args[0], r) || !lex_colour(args[1], g) ||
        !lex_colour(args[2], b)) {
        return false;
    }
    return lex_bounded(args[3], 0, MAX_STOCK, stock);
}

WindowSpec lex_window(char *const *args, int nargs) {
    WindowSpec spec;
    spec.ok = false;
    spec.error = "ARG";
    spec.top = 5;
    for (int i = 0; i < 6; i += 1) {
        spec.bounds[i] = 0;
    }
    if (nargs != 6 && nargs != 7) {
        return spec;
    }
    for (int i = 0; i < 6; i += 1) {
        if (!lex_colour(args[i], &spec.bounds[i])) {
            return spec;
        }
    }
    if (spec.bounds[0] > spec.bounds[3] || spec.bounds[1] > spec.bounds[4] ||
        spec.bounds[2] > spec.bounds[5]) {
        spec.error = "RANGE";
        return spec;
    }
    if (nargs == 7) {
        int64_t top = 0;
        if (!lex_bounded(args[6], 1, MAX_TOP, &top)) {
            return spec;
        }
        spec.top = (int)top;
    }
    spec.ok = true;
    spec.error = NULL;
    return spec;
}

bool lex_rollback_args(char *const *args, int nargs, int64_t *k) {
    if (nargs != 2) {
        return false;
    }
    return lex_bounded(args[1], 1, MAX_ROLLBACK, k);
}
