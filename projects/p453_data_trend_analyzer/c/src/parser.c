#include "app.h"

#include <ctype.h>
#include <limits.h>

void trim_line(char *line) {
    size_t start = 0;
    size_t end = strlen(line);
    while (start < end && isspace((unsigned char)line[start])) {
        start += 1;
    }
    while (end > start && isspace((unsigned char)line[end - 1])) {
        end -= 1;
    }
    line[end] = '\0';
    if (start > 0) {
        size_t index = 0;
        while (line[start + index] != '\0') {
            line[index] = line[start + index];
            index += 1;
        }
        line[index] = '\0';
    }
}

int split_tokens(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return -1;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int parse_int(const char *text, int low, int high, int *out, char *error) {
    if (text == NULL || *text == '\0') {
        strcpy(error, "BAD_INT");
        return 0;
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (text[index] == '\0') {
        strcpy(error, "BAD_INT");
        return 0;
    }
    long long value = 0;
    for (; text[index] != '\0'; index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            strcpy(error, "BAD_INT");
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_MAX) {
            strcpy(error, "RANGE");
            return 0;
        }
    }
    value *= sign;
    if (value < low || value > high) {
        strcpy(error, "RANGE");
        return 0;
    }
    *out = (int)value;
    return 1;
}

int validate_name(const char *text, char *error) {
    size_t length = strlen(text);
    if (length < 1 || length > MAX_NAME) {
        strcpy(error, "BAD_NAME");
        return 0;
    }
    size_t index = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(lower || upper || digit || ch == '_' || ch == '-')) {
            strcpy(error, "BAD_NAME");
            return 0;
        }
        index += 1;
    }
    return 1;
}

int parse_values(const char *csv, int **out, size_t *count, char *error) {
    int *values = (int *)malloc(sizeof(int) * MAX_VALUES);
    if (values == NULL) {
        strcpy(error, "INTERNAL");
        return 0;
    }
    size_t total = 0;
    const char *start = csv;
    while (true) {
        const char *end = strchr(start, ',');
        size_t length = end == NULL ? strlen(start) : (size_t)(end - start);
        if (length == 0 || length >= 64 || total >= MAX_VALUES) {
            free(values);
            strcpy(error, "BAD_VALUES");
            return 0;
        }
        char token[64];
        memcpy(token, start, length);
        token[length] = '\0';
        int value = 0;
        char local[32];
        if (!parse_int(token, -1000000, 1000000, &value, local)) {
            free(values);
            if (strcmp(local, "RANGE") == 0) {
                strcpy(error, "BAD_VALUES");
            } else {
                strcpy(error, "BAD_INT");
            }
            return 0;
        }
        values[total] = value;
        total += 1;
        if (end == NULL) {
            break;
        }
        start = end + 1;
        if (*start == '\0') {
            free(values);
            strcpy(error, "BAD_VALUES");
            return 0;
        }
    }
    if (total < 2) {
        free(values);
        strcpy(error, "BAD_VALUES");
        return 0;
    }
    *out = values;
    *count = total;
    return 1;
}
