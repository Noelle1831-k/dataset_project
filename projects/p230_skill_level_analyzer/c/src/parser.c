#include "app.h"

char g_error[16] = "";

int fail_with(const char *code) {
    snprintf(g_error, sizeof(g_error), "%s", code);
    return 0;
}

char *trim_line(char *line) {
    char *start = line;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start += 1;
    }
    char *stop = start + strlen(start);
    while (stop > start && isspace((unsigned char)stop[-1])) {
        stop -= 1;
    }
    *stop = '\0';
    return start;
}

int split_tokens(char *line, char *tokens[], int max_tokens) {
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
            return max_tokens + 1;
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

int parse_integer(const char *text, int *out) {
    if (text == NULL || *text == '\0') {
        return fail_with("ERR ARG");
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
        return fail_with("ERR ARG");
    }
    long long value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return fail_with("ERR ARG");
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > (long long)MAX_ID) {
            return fail_with("ERR RANGE");
        }
        index += 1;
    }
    value *= sign;
    *out = (int)value;
    return 1;
}

int parse_positive(const char *text, int *out) {
    int value = 0;
    if (!parse_integer(text, &value)) {
        return 0;
    }
    if (value <= 0 || value > MAX_ID) {
        return fail_with("ERR ARG");
    }
    *out = value;
    return 1;
}
