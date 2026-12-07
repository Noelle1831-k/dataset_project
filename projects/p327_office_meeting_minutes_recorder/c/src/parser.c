#include "app.h"

int split_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL) {
        if (count < max_tokens) {
            tokens[count] = token;
        }
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

int parse_integer(const char *token, long long *value) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    int start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (token[start] == '\0') {
        return 0;
    }
    long long parsed = 0;
    int index = start;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        parsed = parsed * 10 + (ch - '0');
        index += 1;
    }
    *value = token[0] == '-' ? -parsed : parsed;
    return 1;
}

const char *check_range(long long value, long long low, long long high) {
    if (value < low || value > high) {
        return "RANGE";
    }
    return NULL;
}

int valid_id(const char *token) {
    size_t length = strlen(token);
    if (length == 0 || length > 31) {
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = token[index];
        int alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

int valid_word(const char *token) {
    size_t length = strlen(token);
    if (length == 0 || length > 31) {
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = token[index];
        int alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-' && ch != '.') {
            return 0;
        }
    }
    return 1;
}

int valid_title(const char *token) {
    size_t length = strlen(token);
    if (length == 0 || length > 64) {
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        unsigned char ch = (unsigned char)token[index];
        if (ch < 33 || ch > 126) {
            return 0;
        }
    }
    return 1;
}

int valid_scope(const char *token) {
    return strcmp(token, "OPEN") == 0 || strcmp(token, "CLOSED") == 0 || strcmp(token, "ALL") == 0;
}
