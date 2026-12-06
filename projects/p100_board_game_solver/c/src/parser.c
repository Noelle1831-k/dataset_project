#include "app.h"

static bool is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n') {
        return true;
    }
    if (ch == '\r' || ch == '\f' || ch == '\v') {
        return true;
    }
    return false;
}

int tokenize(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    int index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && is_space_char(line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        int length = 0;
        while (line[index] != '\0' && !is_space_char(line[index])) {
            if (length < TOKEN_LEN - 1) {
                tokens[count][length] = line[index];
                length += 1;
            }
            index += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
        if (count >= max_tokens) {
            break;
        }
    }
    return count;
}

bool is_identifier(const char *token) {
    int length = (int)strlen(token);
    if (length == 0 || length > 16) {
        return false;
    }
    for (int index = 0; index < length; ++index) {
        char ch = token[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool parse_integer(const char *token, long long *out) {
    int length = (int)strlen(token);
    if (length == 0) {
        return false;
    }
    int index = 0;
    long long sign = 1;
    if (token[0] == '-') {
        sign = -1;
        index = 1;
    } else if (token[0] == '+') {
        index = 1;
    }
    if (index >= length) {
        return false;
    }
    long long value = 0;
    while (index < length) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > 2147483647LL) {
            return false;
        }
        index += 1;
    }
    *out = sign * value;
    return true;
}

bool parse_positive(const char *token, int low, int high, int *out) {
    long long value = 0;
    if (!parse_integer(token, &value)) {
        return false;
    }
    if (value < (long long)low || value > (long long)high) {
        return false;
    }
    *out = (int)value;
    return true;
}

void command_of(char tokens[][TOKEN_LEN], int count, char *out) {
    out[0] = '\0';
    if (count == 0) {
        return;
    }
    int index = 0;
    while (tokens[0][index] != '\0' && index < TOKEN_LEN - 1) {
        char ch = tokens[0][index];
        if (ch >= 'a' && ch <= 'z') {
            out[index] = (char)(ch - 32);
        } else {
            out[index] = ch;
        }
        index += 1;
    }
    out[index] = '\0';
}

int clamp_int(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
