#include "app.h"

int tokenize(char *line, char **argv, int max_args) {
    int count = 0;
    int i = 0;
    while (line[i] != '\0') {
        while (line[i] == ' ' || line[i] == '\t') {
            line[i] = '\0';
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        if (count >= max_args) {
            break;
        }
        argv[count] = &line[i];
        count += 1;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t') {
            i += 1;
        }
        if (line[i] != '\0') {
            line[i] = '\0';
            i += 1;
        }
    }
    return count;
}

int is_ascii_digits(const char *text) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    int i = 0;
    while (text[i] != '\0') {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int parse_uint(const char *text, int limit, int *out) {
    if (!is_ascii_digits(text)) {
        return 0;
    }
    long long value = 0;
    int i = 0;
    while (text[i] != '\0') {
        value = value * 10 + (text[i] - '0');
        if (value > (long long)limit) {
            return 0;
        }
        i += 1;
    }
    *out = (int)value;
    return 1;
}

int valid_token(const char *text, int limit) {
    if (text == NULL) {
        return 0;
    }
    int length = (int)strlen(text);
    if (length == 0 || length > limit) {
        return 0;
    }
    int i = 0;
    while (text[i] != '\0') {
        unsigned char code = (unsigned char)text[i];
        if (code <= 32 || code > 126) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int valid_ident(const char *text, int limit) {
    if (!valid_token(text, limit)) {
        return 0;
    }
    int i = 0;
    while (text[i] != '\0') {
        char ch = text[i];
        int alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = (ch >= '0' && ch <= '9');
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

void upper_text(char *text) {
    int i = 0;
    while (text[i] != '\0') {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 32);
        }
        i += 1;
    }
}
