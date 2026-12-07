#include "app.h"

const char *const CATEGORY_NAMES[CATEGORY_COUNT] = {
    "malware", "phishing", "exfil", "lateral", "recon", "c2"
};

const int CATEGORY_WEIGHTS[CATEGORY_COUNT] = {50, 15, 40, 25, 10, 35};

static int is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r') {
        return 1;
    }
    if (ch == '\n' || ch == '\f' || ch == '\v') {
        return 1;
    }
    return 0;
}

int tokenize_line(const char *line, TokenList *tokens) {
    size_t i = 0;
    int count = 0;
    tokens->count = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && is_space_char(line[i])) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        size_t start = i;
        while (line[i] != '\0' && !is_space_char(line[i])) {
            i += 1;
        }
        if (count < MAX_TOKENS) {
            size_t length = i - start;
            if (length >= TOKEN_CAP) {
                length = TOKEN_CAP - 1;
            }
            memcpy(tokens->items[count], line + start, length);
            tokens->items[count][length] = '\0';
        }
        count += 1;
    }
    tokens->count = count;
    return count;
}

int is_digit_run(const char *text) {
    if (text[0] == '\0') {
        return 0;
    }
    size_t i = 0;
    while (text[i] != '\0') {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int parse_integer(const char *text, int low, int high, int *out) {
    const char *body = text;
    int sign = 1;
    if (body[0] == '-' || body[0] == '+') {
        if (body[0] == '-') {
            sign = -1;
        }
        body += 1;
    }
    if (!is_digit_run(body)) {
        return 0;
    }
    if (strlen(body) > DIGIT_CAP) {
        return 0;
    }
    long long value = 0;
    size_t i = 0;
    while (body[i] != '\0') {
        value = value * 10 + (long long)(body[i] - '0');
        i += 1;
    }
    value *= sign;
    if (value < (long long)low || value > (long long)high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_host(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > HOST_MAX) {
        return 0;
    }
    size_t i = 0;
    while (text[i] != '\0') {
        char ch = text[i];
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
            i += 1;
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            i += 1;
            continue;
        }
        if (ch == '-' || ch == '_' || ch == '.') {
            i += 1;
            continue;
        }
        return 0;
    }
    return 1;
}

int valid_category(const char *text) {
    int i = 0;
    while (i < CATEGORY_COUNT) {
        if (strcmp(text, CATEGORY_NAMES[i]) == 0) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

int category_weight(const char *cat) {
    int weight = 0;
    int i = 0;
    while (i < CATEGORY_COUNT) {
        if (strcmp(cat, CATEGORY_NAMES[i]) == 0) {
            weight = CATEGORY_WEIGHTS[i];
            break;
        }
        i += 1;
    }
    return weight;
}
