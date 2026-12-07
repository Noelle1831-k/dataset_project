#include "app.h"

#include <ctype.h>
#include <errno.h>

int tokenize_line(const char *line, char tokens[][TOKEN_LEN]) {
    int count = 0;
    size_t i = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && isspace((unsigned char)line[i])) {
            i += 1;
        }
        size_t start = i;
        while (line[i] != '\0' && !isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (i > start && count < MAX_TOKENS) {
            size_t length = i - start;
            if (length >= TOKEN_LEN) {
                length = TOKEN_LEN - 1;
            }
            memcpy(tokens[count], line + start, length);
            tokens[count][length] = '\0';
            count += 1;
        }
    }
    return count;
}

bool parse_integer(const char *text, long long *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    char *end = NULL;
    errno = 0;
    long long value = strtoll(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0') {
        return false;
    }
    *out = value;
    return true;
}

void upper_text(const char *src, char *dst, size_t size) {
    if (size == 0) {
        return;
    }
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < size) {
        dst[i] = (char)toupper((unsigned char)src[i]);
        i += 1;
    }
    dst[i] = '\0';
}

int index_in(const char *const *names, int count, const char *token) {
    char upper[TOKEN_LEN];
    upper_text(token, upper, sizeof(upper));
    for (int i = 0; i < count; i += 1) {
        if (strcmp(upper, names[i]) == 0) {
            return i;
        }
    }
    return -1;
}
