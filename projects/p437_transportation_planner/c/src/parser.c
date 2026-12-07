#include "app.h"

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

int split_line(const char *line, char tokens[MAX_TOKENS][MAX_TOKEN_LEN]) {
    int count = 0;
    int length = 0;
    char current[MAX_TOKEN_LEN];
    int index = 0;
    while (line[index] != '\0') {
        char ch = line[index];
        if (is_space_char(ch)) {
            if (length > 0) {
                current[length] = '\0';
                if (count < MAX_TOKENS) {
                    strncpy(tokens[count], current, MAX_TOKEN_LEN - 1);
                    tokens[count][MAX_TOKEN_LEN - 1] = '\0';
                }
                count += 1;
                length = 0;
            }
        } else if (length < MAX_TOKEN_LEN - 1) {
            current[length] = ch;
            length += 1;
        }
        index += 1;
    }
    if (length > 0) {
        current[length] = '\0';
        if (count < MAX_TOKENS) {
            strncpy(tokens[count], current, MAX_TOKEN_LEN - 1);
            tokens[count][MAX_TOKEN_LEN - 1] = '\0';
        }
        count += 1;
    }
    return count;
}

bool is_ascii_alnum(char ch) {
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    return false;
}

bool is_code(const char *token) {
    size_t length = strlen(token);
    size_t index = 0;
    if (length == 0 || length > MAX_CODE_LEN) {
        return false;
    }
    while (index < length) {
        if (!is_ascii_alnum(token[index])) {
            return false;
        }
        index += 1;
    }
    return true;
}

bool is_ident(const char *token) {
    size_t length = strlen(token);
    size_t index = 0;
    if (length == 0 || length > MAX_ID_LEN) {
        return false;
    }
    while (index < length) {
        char ch = token[index];
        if (!is_ascii_alnum(ch) && ch != '_') {
            return false;
        }
        index += 1;
    }
    return true;
}

bool parse_int(const char *token, long long *value) {
    long long total = 0;
    int sign = 1;
    size_t start = 0;
    size_t length = strlen(token);
    size_t index = 0;
    *value = 0;
    if (length == 0 || length > 12) {
        return false;
    }
    if (token[0] == '-') {
        sign = -1;
        start = 1;
    } else if (token[0] == '+') {
        start = 1;
    }
    if (start >= length) {
        return false;
    }
    index = start;
    while (index < length) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > 1000000000LL) {
            return false;
        }
        index += 1;
    }
    *value = total * sign;
    return true;
}

int parse_bounded(const char *token, long long low, long long high, long long *value) {
    long long parsed = 0;
    if (!parse_int(token, &parsed)) {
        *value = 0;
        return 1;
    }
    if (parsed < low || parsed > high) {
        *value = 0;
        return 2;
    }
    *value = parsed;
    return 0;
}

void upper_copy(const char *src, char *dst, int cap) {
    int index = 0;
    if (cap <= 0) {
        return;
    }
    while (src[index] != '\0' && index < cap - 1) {
        char ch = src[index];
        if (ch >= 'a' && ch <= 'z') {
            dst[index] = (char)(ch - 'a' + 'A');
        } else {
            dst[index] = ch;
        }
        index += 1;
    }
    dst[index] = '\0';
}

const char *parse_mode(const char *token) {
    char upper[8];
    upper_copy(token, upper, 8);
    if (strcmp(upper, "BUS") == 0) {
        return "BUS";
    }
    if (strcmp(upper, "TRAIN") == 0) {
        return "TRAIN";
    }
    if (strcmp(upper, "CAR") == 0) {
        return "CAR";
    }
    if (strcmp(upper, "WALK") == 0) {
        return "WALK";
    }
    return NULL;
}
