#include "app.h"

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

static int is_id_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return 1;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    if (ch >= '0' && ch <= '9') {
        return 1;
    }
    return ch == '_';
}

int parser_split(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    int index = 0;
    int length = (int)strlen(line);
    while (index < length) {
        while (index < length && is_space_char(line[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        if (count < max_tokens) {
            tokens[count] = &line[index];
        }
        count += 1;
        while (index < length && !is_space_char(line[index])) {
            index += 1;
        }
        if (index < length) {
            line[index] = '\0';
            index += 1;
        }
    }
    if (count > max_tokens) {
        return max_tokens;
    }
    return count;
}

int parser_int(const char *token, int *value) {
    int start = 0;
    int negative = 0;
    long long parsed = 0;
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (token[start] == '\0') {
        return 0;
    }
    while (token[start] != '\0') {
        char ch = token[start];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > INT_LIMIT) {
            return 0;
        }
        start += 1;
    }
    *value = (int)(negative ? -parsed : parsed);
    return 1;
}

int parser_in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

int parser_valid_id(const char *token) {
    int index = 0;
    if (token == NULL) {
        return 0;
    }
    if (strlen(token) == 0 || strlen(token) > MAX_ID) {
        return 0;
    }
    while (token[index] != '\0') {
        if (!is_id_char(token[index])) {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int parser_valid_category(const char *token) {
    if (!parser_valid_id(token)) {
        return 0;
    }
    return strlen(token) <= MAX_CATEGORY;
}
