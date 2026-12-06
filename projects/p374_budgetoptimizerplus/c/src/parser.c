#include "app.h"

int is_digits(const char *text) {
    size_t start = 0;
    size_t i;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (text[start] == '\0') {
        return 0;
    }
    for (i = start; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
    }
    return 1;
}

int parse_bounded(const char *text, long long limit, long long *out) {
    int negative = 0;
    long long value = 0;
    const char *p = text;
    if (!is_digits(text)) {
        return 0;
    }
    if (*p == '+' || *p == '-') {
        negative = (*p == '-');
        p++;
    }
    while (*p != '\0') {
        int digit = *p - '0';
        if (value > (limit - digit) / 10) {
            return 0;
        }
        value = value * 10 + digit;
        p++;
    }
    if (negative && value > 0) {
        return 0;
    }
    *out = value;
    return 1;
}

int parse_id(const char *text, int *out) {
    long long value = 0;
    if (!parse_bounded(text, MAX_ID, &value) || value == 0) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_money(const char *text, long long *out) {
    return parse_bounded(text, MAX_MONEY, out);
}

int parse_day(const char *text, int *out) {
    long long value = 0;
    if (!parse_bounded(text, MAX_DAY, &value) || value == 0) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_category(const char *text) {
    size_t i;
    size_t length = strlen(text);
    if (length == 0 || length > MAX_CATEGORY) {
        return 0;
    }
    for (i = 0; i < length; i++) {
        char ch = text[i];
        int lower = ch >= 'a' && ch <= 'z';
        int digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        if (count < max_tokens) {
            tokens[count] = p;
            count++;
        }
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
            p++;
        }
        if (*p != '\0') {
            *p = '\0';
            p++;
        }
    }
    return count;
}

char *read_line(FILE *stream) {
    size_t cap = 128;
    size_t length = 0;
    char *buffer = malloc(cap);
    int ch;
    if (buffer == NULL) {
        return NULL;
    }
    while ((ch = fgetc(stream)) != EOF && ch != '\n') {
        if (length + 1 >= cap) {
            char *grown = realloc(buffer, cap * 2);
            if (grown == NULL) {
                free(buffer);
                return NULL;
            }
            buffer = grown;
            cap *= 2;
        }
        buffer[length] = (char)ch;
        length++;
    }
    if (ch == EOF && length == 0) {
        free(buffer);
        return NULL;
    }
    buffer[length] = '\0';
    return buffer;
}
