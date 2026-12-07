#include "app.h"
#include <stdarg.h>

void copy_str(char *dst, size_t cap, const char *src) {
    size_t length = strlen(src);
    if (length >= cap) {
        length = cap - 1;
    }
    memcpy(dst, src, length);
    dst[length] = '\0';
}

bool is_ident(const char *tok, int limit) {
    if (tok == NULL || *tok == '\0') {
        return false;
    }
    int length = (int)strlen(tok);
    if (length > limit) {
        return false;
    }
    for (int i = 0; i < length; i++) {
        char ch = tok[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!digit && !upper && !lower && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool parse_int(const char *tok, int lo, int hi, int *value) {
    if (tok == NULL || *tok == '\0') {
        return false;
    }
    const char *cursor = tok;
    int sign = 1;
    if (*cursor == '+' || *cursor == '-') {
        if (*cursor == '-') {
            sign = -1;
        }
        cursor += 1;
    }
    if (*cursor == '\0') {
        return false;
    }
    long long acc = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return false;
        }
        acc = acc * 10 + (long long)(*cursor - '0');
        if (acc > 1000000000LL) {
            return false;
        }
        cursor += 1;
    }
    if (sign < 0) {
        acc = -acc;
    }
    if (acc < (long long)lo || acc > (long long)hi) {
        return false;
    }
    *value = (int)acc;
    return true;
}

bool parse_tags(const char *tok, char tags[MAX_TAGS][MAX_ID_LEN + 1], int *tag_count) {
    *tag_count = 0;
    if (tok == NULL) {
        return false;
    }
    if (strcmp(tok, "-") == 0) {
        return true;
    }
    const char *start = tok;
    while (true) {
        const char *comma = strchr(start, ',');
        int length = comma == NULL ? (int)strlen(start) : (int)(comma - start);
        if (length <= 0 || length > MAX_ID_LEN) {
            return false;
        }
        char part[MAX_ID_LEN + 1];
        memcpy(part, start, (size_t)length);
        part[length] = '\0';
        if (!is_ident(part, MAX_ID_LEN)) {
            return false;
        }
        for (int i = 0; i < *tag_count; i++) {
            if (strcmp(tags[i], part) == 0) {
                return false;
            }
        }
        if (*tag_count >= MAX_TAGS) {
            return false;
        }
        copy_str(tags[*tag_count], MAX_ID_LEN + 1, part);
        *tag_count += 1;
        if (comma == NULL) {
            break;
        }
        start = comma + 1;
    }
    return true;
}

void tag_text(const char tags[MAX_TAGS][MAX_ID_LEN + 1], int tag_count, char *out, int out_len) {
    if (tag_count <= 0) {
        copy_str(out, (size_t)out_len, "-");
        return;
    }
    copy_str(out, (size_t)out_len, tags[0]);
    for (int i = 1; i < tag_count; i++) {
        size_t used = strlen(out);
        if (used + 1 < (size_t)out_len) {
            out[used] = ',';
            out[used + 1] = '\0';
        }
        size_t remain = (size_t)out_len - strlen(out);
        if (remain > 1) {
            copy_str(out + strlen(out), remain, tags[i]);
        }
    }
}

void out_init(Out *out) {
    out->count = 0;
}

void out_add(Out *out, const char *fmt, ...) {
    if (out->count >= OUT_LINES) {
        return;
    }
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(out->lines[out->count], OUT_LEN, fmt, ap);
    va_end(ap);
    out->count += 1;
}
