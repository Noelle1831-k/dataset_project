#include "app.h"

int tokenize_line(char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    char *pos = line;
    while (*pos != '\0') {
        while (*pos != '\0' && isspace((unsigned char)*pos)) {
            pos += 1;
        }
        if (*pos == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        int len = 0;
        while (*pos != '\0' && isspace((unsigned char)*pos) == 0) {
            if (len < TOKEN_LEN - 1) {
                tokens[count][len] = *pos;
                len += 1;
            }
            pos += 1;
        }
        tokens[count][len] = '\0';
        count += 1;
    }
    return count;
}

int parse_int(const char *text, long long *value) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    const char *body = text;
    int sign = 1;
    if (body[0] == '-') {
        sign = -1;
        body += 1;
    } else if (body[0] == '+') {
        body += 1;
    }
    size_t len = strlen(body);
    if (len == 0 || len > 12) {
        return 0;
    }
    long long acc = 0;
    for (size_t i = 0; i < len; i += 1) {
        if (body[i] < '0' || body[i] > '9') {
            return 0;
        }
        acc = acc * 10 + (body[i] - '0');
        if (acc > INT_LIMIT) {
            return 0;
        }
    }
    *value = sign * acc;
    return 1;
}

int parse_nonneg(const char *text, long long *value) {
    long long parsed = 0;
    if (!parse_int(text, &parsed)) {
        return 0;
    }
    if (parsed < 0) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int parse_id(const char *text, int *value) {
    long long parsed = 0;
    if (!parse_int(text, &parsed)) {
        return 0;
    }
    if (parsed <= 0) {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

int parse_parent(const char *text, int *value) {
    if (text != NULL && strcmp(text, "-") == 0) {
        *value = 0;
        return 1;
    }
    return parse_id(text, value);
}

int valid_name(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t len = strlen(text);
    if (len == 0 || len > 64) {
        return 0;
    }
    for (size_t i = 0; i < len; i += 1) {
        int code = (int)text[i];
        if (code < 33 || code > 126 || text[i] == '/') {
            return 0;
        }
    }
    return 1;
}

void command_of(char tokens[][TOKEN_LEN], int count, char *out) {
    if (count <= 0) {
        out[0] = '\0';
        return;
    }
    size_t len = strlen(tokens[0]);
    if (len >= TOKEN_LEN) {
        len = TOKEN_LEN - 1;
    }
    for (size_t i = 0; i < len; i += 1) {
        out[i] = (char)toupper((unsigned char)tokens[0][i]);
    }
    out[len] = '\0';
}
