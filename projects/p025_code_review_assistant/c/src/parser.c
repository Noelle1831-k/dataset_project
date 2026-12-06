#include "app.h"

int parser_is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

int parser_is_blank(const char *line) {
    int i = 0;
    while (line[i] != '\0') {
        if (!parser_is_space(line[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

int parser_count_words(const char *raw) {
    int words = 0;
    int i = 0;
    while (raw[i] != '\0') {
        if (parser_is_space(raw[i])) {
            i++;
            continue;
        }
        words++;
        while (raw[i] != '\0' && !parser_is_space(raw[i])) {
            i++;
        }
    }
    return words;
}

long parser_parse_count(const char *raw) {
    int start = 0;
    while (parser_is_space(raw[start])) {
        start++;
    }
    int end = (int)strlen(raw);
    while (end > start && parser_is_space(raw[end - 1])) {
        end--;
    }
    if (end <= start) {
        return -1;
    }
    long value = 0;
    for (int i = start; i < end; i++) {
        char ch = raw[i];
        if (ch < '0' || ch > '9') {
            return -1;
        }
        value = value * 10 + (ch - '0');
        if (value > ID_CEILING) {
            return ID_CEILING;
        }
    }
    return value;
}

char *parser_trim_copy(const char *src) {
    int len = (int)strlen(src);
    int head = 0;
    while (head < len && parser_is_space(src[head])) {
        head++;
    }
    while (len > head && parser_is_space(src[len - 1])) {
        len--;
    }
    char *out = (char *)malloc((size_t)(len - head) + 1);
    if (out == NULL) {
        return NULL;
    }
    memcpy(out, src + head, (size_t)(len - head));
    out[len - head] = '\0';
    return out;
}
