#include "app.h"

int split_line(char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        int length = (int)(cursor - start);
        if (length >= MAX_TOKEN || count >= max_tokens) {
            return -1;
        }
        memcpy(tokens[count], start, (size_t)length);
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

int valid_name(const char *token) {
    int length = (int)strlen(token);
    if (length < 1 || length > MAX_ID) {
        return 0;
    }
    int i = 0;
    while (i < length) {
        char ch = token[i];
        int alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int parse_int_token(const char *token, int *value) {
    if (token == NULL || *token == '\0') {
        return 0;
    }
    const char *cursor = token;
    int sign = 1;
    if (*cursor == '+' || *cursor == '-') {
        if (*cursor == '-') {
            sign = -1;
        }
        cursor += 1;
    }
    if (*cursor == '\0') {
        return 0;
    }
    long long number = 0;
    int overflow = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return 0;
        }
        if (!overflow) {
            number = number * 10 + (long long)(*cursor - '0');
            if (number > 1000000000LL) {
                overflow = 1;
            }
        }
        cursor += 1;
    }
    if (overflow) {
        return 2;
    }
    number *= (long long)sign;
    *value = (int)number;
    return 1;
}

int bounded_token(const char *token, int low, int high, int *value, char *out) {
    int parsed = parse_int_token(token, value);
    if (parsed == 0) {
        set_error(out, "SYNTAX");
        return 0;
    }
    if (parsed == 2 || *value < low || *value > high) {
        set_error(out, "RANGE");
        return 0;
    }
    return 1;
}

void upper_copy(const char *source, char *dest, int capacity) {
    int i = 0;
    while (source[i] != '\0' && i < capacity - 1) {
        dest[i] = (char)toupper((unsigned char)source[i]);
        i += 1;
    }
    dest[i] = '\0';
}

void lower_copy(const char *source, char *dest, int capacity) {
    int i = 0;
    while (source[i] != '\0' && i < capacity - 1) {
        dest[i] = (char)tolower((unsigned char)source[i]);
        i += 1;
    }
    dest[i] = '\0';
}

void set_error(char *out, const char *code) {
    snprintf(out, OUT_SIZE, "ERR %s", code);
}
