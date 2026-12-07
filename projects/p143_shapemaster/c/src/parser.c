#include "app.h"

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int tokenize_line(const char *line, TokenList *out) {
    int count = 0;
    const char *pos = line;
    out->count = 0;
    while (*pos != '\0' && count < MAX_TOKENS) {
        if (is_space_char(*pos)) {
            pos += 1;
            continue;
        }
        int len = 0;
        while (*pos != '\0' && !is_space_char(*pos) && len < MAX_TOKEN_LEN - 1) {
            out->items[count][len] = *pos;
            len += 1;
            pos += 1;
        }
        out->items[count][len] = '\0';
        count += 1;
        while (*pos != '\0' && !is_space_char(*pos)) {
            pos += 1;
        }
    }
    out->count = count;
    return count;
}

void tokens_slice(const TokenList *src, int start, TokenList *dst) {
    int idx = start;
    int out = 0;
    dst->count = 0;
    while (idx < src->count && out < MAX_TOKENS) {
        strncpy(dst->items[out], src->items[idx], MAX_TOKEN_LEN - 1);
        dst->items[out][MAX_TOKEN_LEN - 1] = '\0';
        out += 1;
        idx += 1;
    }
    dst->count = out;
}

int parse_int(const char *tok, long long *out) {
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    int idx = 0;
    long long sign = 1;
    if (tok[0] == '+' || tok[0] == '-') {
        sign = (tok[0] == '-') ? -1 : 1;
        idx = 1;
    }
    if (tok[idx] == '\0') {
        return 0;
    }
    long long value = 0;
    while (tok[idx] != '\0') {
        char ch = tok[idx];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > 1000000000LL) {
            return 0;
        }
        idx += 1;
    }
    *out = sign * value;
    return 1;
}

bool valid_id(long long value) {
    return value >= 1 && value <= 1000000LL;
}

bool valid_group(long long value) {
    return value >= 1 && value <= 1000000LL;
}

bool valid_coord(long long value) {
    return value >= -100000LL && value <= 100000LL;
}

bool valid_size(long long value) {
    return value >= 1 && value <= 10000LL;
}

bool valid_color(long long value) {
    return value >= 0 && value <= 15LL;
}

int parse_type(const char *tok, ShapeKind *kind) {
    if (strcmp(tok, "rect") == 0) {
        *kind = SHAPE_RECT;
        return 1;
    }
    if (strcmp(tok, "circle") == 0) {
        *kind = SHAPE_CIRCLE;
        return 1;
    }
    if (strcmp(tok, "tri") == 0) {
        *kind = SHAPE_TRI;
        return 1;
    }
    if (strcmp(tok, "poly") == 0) {
        *kind = SHAPE_POLY;
        return 1;
    }
    return 0;
}

char parse_axis(const char *tok) {
    if (strcmp(tok, "x") == 0) {
        return 'x';
    }
    if (strcmp(tok, "y") == 0) {
        return 'y';
    }
    return '\0';
}

const char *check_shape_args(long long sid, long long x, long long y, long long w,
                             long long h, long long color) {
    if (!valid_id(sid)) {
        return "RANGE";
    }
    if (!valid_coord(x) || !valid_coord(y)) {
        return "RANGE";
    }
    if (!valid_size(w) || !valid_size(h)) {
        return "RANGE";
    }
    if (!valid_color(color)) {
        return "RANGE";
    }
    return NULL;
}

size_t append_text(char *out, size_t cap, size_t used, const char *text) {
    if (used >= cap) {
        return used;
    }
    size_t available = cap - used - 1;
    size_t len = strlen(text);
    if (len > available) {
        len = available;
    }
    memcpy(out + used, text, len);
    used += len;
    out[used] = '\0';
    return used;
}
