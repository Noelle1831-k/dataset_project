#include "app.h"

static int is_space_char(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

void copy_token(char *dst, const char *src, size_t cap) {
    size_t n = strlen(src);
    if (n >= cap) {
        n = cap - 1;
    }
    memcpy(dst, src, n);
    dst[n] = '\0';
}

void split_line(const char *line, char (*tokens)[MAX_TOKEN], int *count) {
    int used = 0;
    size_t i = 0;
    size_t len = strlen(line);
    while (i < len && used < MAX_TOKENS) {
        while (i < len && is_space_char(line[i])) {
            i += 1;
        }
        if (i >= len) {
            break;
        }
        size_t start = i;
        while (i < len && !is_space_char(line[i])) {
            i += 1;
        }
        size_t width = i - start;
        if (width >= MAX_TOKEN) {
            width = MAX_TOKEN - 1;
        }
        memcpy(tokens[used], line + start, width);
        tokens[used][width] = '\0';
        used += 1;
    }
    *count = used;
}

int parse_int_token(const char *tok, int *value) {
    size_t i = 0;
    int sign = 1;
    if (tok[i] == '+' || tok[i] == '-') {
        if (tok[i] == '-') {
            sign = -1;
        }
        i += 1;
    }
    if (tok[i] == '\0') {
        return 0;
    }
    long long acc = 0;
    while (tok[i] != '\0') {
        if (tok[i] < '0' || tok[i] > '9') {
            return 0;
        }
        acc = acc * 10 + (tok[i] - '0');
        if (acc > 100000) {
            return 0;
        }
        i += 1;
    }
    *value = (int)(sign * acc);
    return 1;
}

int parse_int_in(const char *tok, int low, int high, int *value) {
    int parsed = 0;
    if (!parse_int_token(tok, &parsed)) {
        return 0;
    }
    if (parsed < low || parsed > high) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int parse_id_token(const char *tok, char *out) {
    size_t len = strlen(tok);
    if (len < 1 || len > 15) {
        return 0;
    }
    for (size_t i = 0; i < len; i += 1) {
        char c = tok[i];
        int ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                 (c >= '0' && c <= '9') || c == '_';
        if (!ok) {
            return 0;
        }
    }
    copy_token(out, tok, 16);
    return 1;
}

int parse_color_token(const char *tok, char *out) {
    size_t len = strlen(tok);
    if (len < 1 || len > 8) {
        return 0;
    }
    for (size_t i = 0; i < len; i += 1) {
        char c = tok[i];
        int ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                 (c >= '0' && c <= '9');
        if (!ok) {
            return 0;
        }
    }
    for (size_t i = 0; i < len; i += 1) {
        char c = tok[i];
        if (c >= 'A' && c <= 'Z') {
            c = (char)(c - 'A' + 'a');
        }
        out[i] = c;
    }
    out[len] = '\0';
    return 1;
}

const char *parse_canvas_header(char (*args)[MAX_TOKEN], int nargs, Canvas *target) {
    if (nargs != 4) {
        return "ARGS";
    }
    if (!parse_id_token(args[0], target->id)) {
        return "SYNTAX";
    }
    if (!parse_color_token(args[3], target->bg)) {
        return "SYNTAX";
    }
    if (!parse_int_in(args[1], 1, MAX_DIM, &target->w)) {
        return "RANGE";
    }
    if (!parse_int_in(args[2], 1, MAX_DIM, &target->h)) {
        return "RANGE";
    }
    target->newbg[0] = '\0';
    target->subject = 0;
    target->applied = 0;
    target->version = 0;
    memset(target->mask, 0, sizeof(target->mask));
    return NULL;
}

const char *parse_rect(char (*args)[MAX_TOKEN], int nargs, char *cid, int *x, int *y, int *rw, int *rh) {
    if (nargs != 5) {
        return "ARGS";
    }
    if (!parse_id_token(args[0], cid)) {
        return "SYNTAX";
    }
    if (!parse_int_token(args[1], x) || !parse_int_token(args[2], y)) {
        return "SYNTAX";
    }
    if (!parse_int_token(args[3], rw) || !parse_int_token(args[4], rh)) {
        return "SYNTAX";
    }
    if (*x < 0 || *y < 0 || *rw < 1 || *rh < 1) {
        return "RANGE";
    }
    return NULL;
}

const char *parse_refine(char (*args)[MAX_TOKEN], int nargs, char *cid, char *mode, int *steps) {
    if (nargs != 3) {
        return "ARGS";
    }
    if (!parse_id_token(args[0], cid)) {
        return "SYNTAX";
    }
    char lower[9];
    if (!parse_color_token(args[1], lower)) {
        return "SYNTAX";
    }
    if (strcmp(lower, "grow") != 0 && strcmp(lower, "shrink") != 0) {
        return "SYNTAX";
    }
    copy_token(mode, lower, 9);
    if (!parse_int_in(args[2], 0, 16, steps)) {
        return "RANGE";
    }
    return NULL;
}

const char *parse_rank(char (*args)[MAX_TOKEN], int nargs, int *limit, int *floor) {
    if (nargs < 1 || nargs > 2) {
        return "ARGS";
    }
    if (!parse_int_in(args[0], 1, 1000, limit)) {
        return "RANGE";
    }
    *floor = 0;
    if (nargs == 2) {
        if (!parse_int_in(args[1], 0, 10000, floor)) {
            return "RANGE";
        }
    }
    return NULL;
}
