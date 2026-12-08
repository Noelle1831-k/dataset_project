#include "common.h"

const char *st_text(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUP: return "DUP";
        case ST_NO_PUZZLE: return "NO_PUZZLE";
        case ST_BOUNDS: return "BOUNDS";
        case ST_COLLISION: return "COLLISION";
        case ST_SHAPE: return "SHAPE";
        case ST_ID: return "ID";
        case ST_PATTERN: return "PATTERN";
        case ST_HISTORY: return "HISTORY";
        case ST_CAPACITY: return "CAPACITY";
        case ST_STATUS: return "STATUS";
        case ST_SORT: return "SORT";
        case ST_COMMAND: return "COMMAND";
        default: return "INTERNAL";
    }
}

static void upper_copy(char *dest, size_t cap, const char *src) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        dest[i] = (char)toupper((unsigned char)src[i]);
        ++i;
    }
    dest[i] = '\0';
}

static int shape_letter(char ch) {
    switch (ch) {
        case 'S': case 's': return SHAPE_SQUARE;
        case 'T': case 't': return SHAPE_TRIANGLE;
        case 'C': case 'c': return SHAPE_CIRCLE;
        default: return SHAPE_EMPTY;
    }
}

StatusCode lex_parse_line(char *raw, LexLine *out) {
    char *token;
    size_t len;
    out->command[0] = '\0';
    out->count = 0;
    len = strlen(raw);
    if (len > 0 && raw[len - 1] == '\n') raw[--len] = '\0';
    if (len > 0 && raw[len - 1] == '\r') raw[--len] = '\0';
    token = strtok(raw, " \t\r\n");
    if (token == NULL) return ST_OK;
    upper_copy(out->command, sizeof(out->command), token);
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *eq;
        int i;
        if (out->count >= MAX_TOKENS) return ST_BAD_ARG;
        eq = strchr(token, '=');
        if (eq == NULL || eq == token || eq[1] == '\0') return ST_BAD_ARG;
        if ((size_t)(eq - token) >= KEY_LEN || strlen(eq + 1) >= VAL_LEN) return ST_BAD_ARG;
        for (i = 0; token + i < eq; ++i) {
            char ch = token[i];
            if (!isalnum((unsigned char)ch) && ch != '_') return ST_BAD_ARG;
            out->keys[out->count][i] = (char)tolower((unsigned char)ch);
        }
        out->keys[out->count][i] = '\0';
        strcpy(out->vals[out->count], eq + 1);
        for (i = 0; i < out->count; ++i) {
            if (strcmp(out->keys[i], out->keys[out->count]) == 0) return ST_BAD_ARG;
        }
        ++out->count;
    }
    return ST_OK;
}

const char *lex_get(const LexLine *line, const char *key) {
    int i;
    for (i = 0; i < line->count; ++i) {
        if (strcmp(line->keys[i], key) == 0) return line->vals[i];
    }
    return NULL;
}

StatusCode lex_check_keys(const LexLine *line, const char *const *required, int nreq,
                          const char *const *optional, int nopt) {
    int i;
    int j;
    for (i = 0; i < line->count; ++i) {
        bool allowed = false;
        for (j = 0; j < nreq; ++j) {
            if (strcmp(line->keys[i], required[j]) == 0) allowed = true;
        }
        for (j = 0; j < nopt; ++j) {
            if (strcmp(line->keys[i], optional[j]) == 0) allowed = true;
        }
        if (!allowed) return ST_BAD_ARG;
    }
    for (j = 0; j < nreq; ++j) {
        if (lex_get(line, required[j]) == NULL) return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_parse_int(const char *raw, int low, int high, int *out) {
    size_t i = 0;
    size_t start;
    int64_t value = 0;
    bool negative = false;
    if (raw == NULL || raw[0] == '\0') return ST_BAD_ARG;
    if (raw[0] == '-') {
        negative = true;
        i = 1;
    }
    start = i;
    if (raw[i] == '\0') return ST_BAD_ARG;
    for (; raw[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)raw[i])) return ST_BAD_ARG;
        value = value * 10 + (raw[i] - '0');
        if (value > INT64_C(1000000000)) return ST_BAD_ARG;
    }
    if (i == start) return ST_BAD_ARG;
    if (negative) value = -value;
    if (value < low || value > high) return ST_BAD_ARG;
    *out = (int)value;
    return ST_OK;
}

StatusCode lex_parse_shape(const char *raw, int *shape) {
    char name[32];
    upper_copy(name, sizeof(name), raw);
    if (strcmp(name, "S") == 0 || strcmp(name, "SQUARE") == 0) {
        *shape = SHAPE_SQUARE;
        return ST_OK;
    }
    if (strcmp(name, "T") == 0 || strcmp(name, "TRIANGLE") == 0) {
        *shape = SHAPE_TRIANGLE;
        return ST_OK;
    }
    if (strcmp(name, "C") == 0 || strcmp(name, "CIRCLE") == 0) {
        *shape = SHAPE_CIRCLE;
        return ST_OK;
    }
    return ST_SHAPE;
}

StatusCode lex_decode_pattern(const char *raw, int rows, int cols, Puzzle *puzzle) {
    char copy[MAX_LINE];
    char *token;
    int idx = 0;
    int expected;
    if (rows < 1 || cols < 1 || rows > MAX_ROWS || cols > MAX_COLS) return ST_BAD_ARG;
    expected = rows * cols;
    if (strlen(raw) >= sizeof(copy)) return ST_BAD_ARG;
    strcpy(copy, raw);
    if (dom_puzzle_init(puzzle, rows, cols) != ST_OK) return ST_BAD_ARG;
    token = strtok(copy, ",");
    while (token != NULL) {
        int shape = SHAPE_EMPTY;
        if (idx >= expected) return ST_BAD_ARG;
        if (strcmp(token, ".") != 0) {
            if (strlen(token) != 2 || token[1] < '0' || token[1] > '3') return ST_PATTERN;
            shape = shape_letter(token[0]);
            if (shape == SHAPE_EMPTY) return ST_PATTERN;
            puzzle->slot_shape[idx] = shape;
            puzzle->slot_rot[idx] = token[1] - '0';
            ++puzzle->slots;
        }
        ++idx;
        token = strtok(NULL, ",");
    }
    if (idx != expected) return ST_BAD_ARG;
    return ST_OK;
}
