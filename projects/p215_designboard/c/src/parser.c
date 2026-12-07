#include "app.h"

static const char *KIND_NAMES[4] = {"SHAPE", "IMAGE", "ICON", "NOTE"};

void out_reset(Out *out) {
    out->count = 0;
}

void out_add(Out *out, const char *fmt, ...) {
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(out->lines[out->count], MAX_LINE_LEN, fmt, ap);
    va_end(ap);
    out->count += 1;
}

int tokenize(const char *line, char tokens[MAX_TOKENS][MAX_TOKEN]) {
    int count = 0;
    size_t i = 0;
    while (line[i] != '\0') {
        while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n') {
            i++;
        }
        if (line[i] == '\0') {
            break;
        }
        if (count >= MAX_TOKENS) {
            break;
        }
        int len = 0;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' &&
               line[i] != '\r' && line[i] != '\n') {
            if (len < MAX_TOKEN - 1) {
                tokens[count][len] = line[i];
                len++;
            }
            i++;
        }
        tokens[count][len] = '\0';
        count += 1;
    }
    return count;
}

int parse_int(const char *tok, long long *out) {
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    int start = 0;
    int negative = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        negative = tok[0] == '-';
        start = 1;
    }
    if (tok[start] == '\0') {
        return 0;
    }
    long long value = 0;
    int i = start;
    while (tok[i] != '\0') {
        if (tok[i] < '0' || tok[i] > '9') {
            return 0;
        }
        value = value * 10 + (tok[i] - '0');
        if (value > 1000000000000000LL) {
            return 0;
        }
        i++;
    }
    *out = negative ? -value : value;
    return 1;
}

int parse_bounded(const char *tok, long long lo, long long hi, long long *out) {
    long long value = 0;
    if (!parse_int(tok, &value)) {
        return 0;
    }
    if (value < lo || value > hi) {
        return 0;
    }
    *out = value;
    return 1;
}

int is_ident(const char *tok) {
    if (tok == NULL) {
        return 0;
    }
    size_t len = strlen(tok);
    if (len == 0 || len > 16) {
        return 0;
    }
    size_t i = 0;
    while (i < len) {
        char ch = tok[i];
        int lower = ch >= 'a' && ch <= 'z';
        int digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return 0;
        }
        i++;
    }
    return 1;
}

int parse_kind(const char *tok, int *out) {
    if (tok == NULL) {
        return 0;
    }
    char upper[MAX_TOKEN];
    size_t i = 0;
    while (tok[i] != '\0' && i < MAX_TOKEN - 1) {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            upper[i] = (char)(ch - 'a' + 'A');
        } else {
            upper[i] = ch;
        }
        i++;
    }
    upper[i] = '\0';
    int index = 0;
    while (index < 4) {
        if (strcmp(upper, KIND_NAMES[index]) == 0) {
            *out = index;
            return 1;
        }
        index++;
    }
    return 0;
}

const char *kind_name(int kind) {
    if (kind < 0 || kind > 3) {
        return "NOTE";
    }
    return KIND_NAMES[kind];
}

int area_of(const Element *elem) {
    return elem->w * elem->h;
}

long long squared_distance(int ax, int ay, int aw, int ah,
                           int bx, int by, int bw, int bh) {
    long long dx = (long long)bx * 2 + bw - ((long long)ax * 2 + aw);
    long long dy = (long long)by * 2 + bh - ((long long)ay * 2 + ah);
    return (dx * dx + dy * dy) / 4;
}

int inside_box(const Element *elem, int bx, int by, int bw, int bh) {
    if (elem->x < bx || elem->y < by) {
        return 0;
    }
    if (elem->x + elem->w > bx + bw) {
        return 0;
    }
    if (elem->y + elem->h > by + bh) {
        return 0;
    }
    return 1;
}

int contains_rect(int x, int y, int w, int h, int px, int py, int pw, int ph) {
    if (px < x || py < y) {
        return 0;
    }
    if (px + pw > x + w) {
        return 0;
    }
    if (py + ph > y + h) {
        return 0;
    }
    return 1;
}
