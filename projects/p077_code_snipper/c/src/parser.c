#include "app.h"
#include <ctype.h>

static const char *LANGS[] = {"py", "js", "cpp", "c", "go", "rs", "java", "sh"};

int is_space_ch(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\v' || ch == '\f';
}

int ascii_lower(int ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return ch + 32;
    }
    return ch;
}

int strieq(const char *left, const char *right) {
    while (*left && *right) {
        if (ascii_lower((unsigned char)*left) != ascii_lower((unsigned char)*right)) {
            return 0;
        }
        left++;
        right++;
    }
    return *left == '\0' && *right == '\0';
}

int take_fields(const char *line, int count, char fields[][TOKEN_MAX], char *rest, int rest_cap) {
    int found = 0;
    size_t idx = 0;
    size_t size = strlen(line);
    while (found < count) {
        while (idx < size && is_space_ch(line[idx])) {
            idx++;
        }
        if (idx >= size) {
            break;
        }
        size_t start = idx;
        while (idx < size && !is_space_ch(line[idx])) {
            idx++;
        }
        size_t span = idx - start;
        if (span > TOKEN_MAX - 1) {
            span = TOKEN_MAX - 1;
        }
        memcpy(fields[found], line + start, span);
        fields[found][span] = '\0';
        found++;
    }
    while (idx < size && is_space_ch(line[idx])) {
        idx++;
    }
    size_t remain = size - idx;
    if (remain > (size_t)(rest_cap - 1)) {
        remain = (size_t)(rest_cap - 1);
    }
    memcpy(rest, line + idx, remain);
    rest[remain] = '\0';
    while (remain > 0 && is_space_ch(rest[remain - 1])) {
        remain--;
        rest[remain] = '\0';
    }
    return found;
}

int split_tokens(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int found = 0;
    size_t idx = 0;
    size_t size = strlen(line);
    while (idx < size && found < max_tokens) {
        while (idx < size && is_space_ch(line[idx])) {
            idx++;
        }
        if (idx >= size) {
            break;
        }
        size_t start = idx;
        while (idx < size && !is_space_ch(line[idx])) {
            idx++;
        }
        size_t span = idx - start;
        if (span > TOKEN_MAX - 1) {
            span = TOKEN_MAX - 1;
        }
        memcpy(tokens[found], line + start, span);
        tokens[found][span] = '\0';
        found++;
    }
    return found;
}

int parse_int(const char *text, int low, int high, int *out) {
    if (text == NULL) {
        return 0;
    }
    const char *scan = text;
    while (*scan && is_space_ch(*scan)) {
        scan++;
    }
    const char *end = scan + strlen(scan);
    while (end > scan && is_space_ch(end[-1])) {
        end--;
    }
    if (scan == end) {
        return 0;
    }
    if (*scan == '+') {
        scan++;
    } else if (*scan == '-') {
        return 0;
    }
    int digits = 0;
    long long value = 0;
    const char *p = scan;
    while (p < end) {
        if (*p < '0' || *p > '9') {
            return 0;
        }
        value = value * 10 + (*p - '0');
        digits++;
        p++;
    }
    if (digits == 0 || digits > 9) {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_id(const char *text) {
    if (text == NULL || *text == '\0') {
        return 0;
    }
    if (strlen(text) > MAX_ID_LEN) {
        return 0;
    }
    if (text[0] < 'a' || text[0] > 'z') {
        return 0;
    }
    for (const char *p = text + 1; *p; p++) {
        if ((*p >= 'a' && *p <= 'z') || (*p >= '0' && *p <= '9') || *p == '-' || *p == '_') {
            continue;
        }
        return 0;
    }
    return 1;
}

int valid_lang(const char *text) {
    for (int i = 0; i < 8; i++) {
        if (strcmp(text, LANGS[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int valid_title(const char *text) {
    if (text == NULL || *text == '\0') {
        return 0;
    }
    if (strlen(text) > MAX_TITLE_LEN) {
        return 0;
    }
    for (const char *p = text; *p; p++) {
        char ch = *p;
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
            (ch >= '0' && ch <= '9') || ch == '_' || ch == '-') {
            continue;
        }
        return 0;
    }
    return 1;
}

int parse_tags(const char *text, char tags[][MAX_TAG_LEN + 1], int *count) {
    *count = 0;
    if (text == NULL || *text == '\0') {
        return 0;
    }
    if (strcmp(text, "-") == 0) {
        return 1;
    }
    const char *p = text;
    while (1) {
        const char *comma = strchr(p, ',');
        size_t span = comma ? (size_t)(comma - p) : strlen(p);
        if (span == 0 || span > MAX_TAG_LEN) {
            return 0;
        }
        if (*count >= MAX_TAGS) {
            return 0;
        }
        for (size_t i = 0; i < span; i++) {
            char ch = p[i];
            if ((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '-' || ch == '_') {
                continue;
            }
            return 0;
        }
        memcpy(tags[*count], p, span);
        tags[*count][span] = '\0';
        for (int j = 0; j < *count; j++) {
            if (strcmp(tags[j], tags[*count]) == 0) {
                return 0;
            }
        }
        (*count)++;
        if (!comma) {
            break;
        }
        p = comma + 1;
    }
    return 1;
}

void render_title(const char *src, char *dst) {
    size_t i = 0;
    for (; src[i]; i++) {
        dst[i] = src[i] == '_' ? ' ' : src[i];
    }
    dst[i] = '\0';
}

int decode_body(const char *text, char body[][MAX_BODY_LINE_LEN + 1], int *count) {
    *count = 0;
    if (text == NULL || *text == '\0' || strlen(text) > MAX_BODY_CHARS) {
        return 0;
    }
    const char *p = text;
    while (1) {
        const char *tilde = strchr(p, '~');
        size_t span = tilde ? (size_t)(tilde - p) : strlen(p);
        if (span > MAX_BODY_LINE_LEN || *count >= MAX_BODY_LINES) {
            return 0;
        }
        for (size_t i = 0; i < span; i++) {
            int code = (int)p[i];
            if ((code < 32 && p[i] != '\t') || code > 126) {
                return 0;
            }
        }
        memcpy(body[*count], p, span);
        body[*count][span] = '\0';
        (*count)++;
        if (!tilde) {
            break;
        }
        p = tilde + 1;
    }
    return 1;
}
