#include "app.h"
#include <ctype.h>

int split_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < MAX_TOKEN - 1 && count < max_tokens) {
                tokens[count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        if (count < max_tokens) {
            tokens[count][length] = '\0';
            count += 1;
        }
    }
    return count;
}

const char *parse_int(const char *token, int *out) {
    if (token == NULL || token[0] == '\0') {
        return "INT";
    }
    int pos = 0;
    int sign = 1;
    if (token[0] == '-' || token[0] == '+') {
        if (token[0] == '-') {
            sign = -1;
        }
        pos = 1;
    }
    if (token[pos] == '\0') {
        return "INT";
    }
    long long value = 0;
    while (token[pos] != '\0') {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return "INT";
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000) {
            return "INT";
        }
        pos += 1;
    }
    *out = (int)(value * sign);
    return NULL;
}

int valid_id(const char *token) {
    if (token == NULL) {
        return 0;
    }
    size_t length = strlen(token);
    if (length == 0 || length > 12) {
        return 0;
    }
    if (token[0] < 'a' || token[0] > 'z') {
        return 0;
    }
    for (size_t i = 1; i < length; i += 1) {
        char ch = token[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(lower || digit || ch == '_')) {
            return 0;
        }
    }
    return 1;
}

const char *parse_kind(const char *token, int *out) {
    if (strcmp(token, "room") == 0) {
        *out = 1;
        return NULL;
    }
    if (strcmp(token, "corridor") == 0) {
        *out = 2;
        return NULL;
    }
    if (strcmp(token, "trap") == 0) {
        *out = 3;
        return NULL;
    }
    if (strcmp(token, "treasure") == 0) {
        *out = 4;
        return NULL;
    }
    return "TYPE";
}

const char *kind_name(int kind) {
    static const char *names[] = {"room", "corridor", "trap", "treasure"};
    if (kind < 1 || kind > 4) {
        return "unknown";
    }
    return names[kind - 1];
}
