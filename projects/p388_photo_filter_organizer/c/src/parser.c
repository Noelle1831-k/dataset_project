#include "app.h"

#include <ctype.h>
#include <limits.h>

const char *result_error(int code) {
    switch (code) {
        case RES_ARGS:
            return "ERR ARGS";
        case RES_NUM:
            return "ERR NUM";
        case RES_RANGE:
            return "ERR RANGE";
        case RES_NOT_FOUND:
            return "ERR NOT_FOUND";
        case RES_DUP_ID:
            return "ERR DUP_ID";
        case RES_FIELD:
            return "ERR FIELD";
        case RES_TOKEN:
            return "ERR TOKEN";
        case RES_TAGS:
            return "ERR TAGS";
        case RES_CAPACITY:
            return "ERR CAPACITY";
        case RES_NO_UNDO:
            return "ERR NO_UNDO";
        default:
            return "ERR CMD";
    }
}

int split_tokens(char *line, char **tokens, int max_tokens) {
    int count = 0;
    int pos = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return -1;
        }
        tokens[count] = &line[pos];
        count += 1;
        while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (line[pos] != '\0') {
            line[pos] = '\0';
            pos += 1;
        }
    }
    return count;
}

int parse_int_strict(const char *text, int *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    int pos = 0;
    int sign = 1;
    if (text[pos] == '+' || text[pos] == '-') {
        if (text[pos] == '-') {
            sign = -1;
        }
        pos += 1;
    }
    if (text[pos] == '\0') {
        return 0;
    }
    long long value = 0;
    while (text[pos] != '\0') {
        if (text[pos] < '0' || text[pos] > '9') {
            return 0;
        }
        value = value * 10 + (text[pos] - '0');
        if (value > (long long)INT_MAX + 1) {
            return 0;
        }
        pos += 1;
    }
    value *= sign;
    if (value < INT_MIN || value > INT_MAX) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_token(const char *text, int limit) {
    if (text == NULL) {
        return 0;
    }
    int length = (int)strlen(text);
    if (length == 0 || length > limit) {
        return 0;
    }
    for (int idx = 0; idx < length; idx += 1) {
        char ch = text[idx];
        int alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

int valid_tag(const char *text) {
    return valid_token(text, MAX_TAG_LEN);
}

int parse_tags(const char *text, char tags[][MAX_TAG_LEN + 1], int *count) {
    *count = 0;
    if (strcmp(text, "-") == 0) {
        return 1;
    }
    if (text[0] == '\0' || strlen(text) > 127) {
        return 0;
    }
    char buffer[128];
    strcpy(buffer, text);
    int length = (int)strlen(buffer);
    int start = 0;
    for (int pos = 0; pos <= length; pos += 1) {
        if (buffer[pos] != ',' && buffer[pos] != '\0') {
            continue;
        }
        int terminal = buffer[pos] == '\0';
        buffer[pos] = '\0';
        if (!valid_tag(&buffer[start])) {
            return 0;
        }
        for (int idx = 0; idx < *count; idx += 1) {
            if (strcmp(tags[idx], &buffer[start]) == 0) {
                return 0;
            }
        }
        if (*count >= MAX_TAGS) {
            return 0;
        }
        strcpy(tags[*count], &buffer[start]);
        *count += 1;
        if (terminal) {
            break;
        }
        start = pos + 1;
        if (start == length) {
            return 0;
        }
    }
    return 1;
}

void join_tags(const char tags[][MAX_TAG_LEN + 1], int count, char *out, int size) {
    int used = 0;
    if (count == 0) {
        snprintf(out, (size_t)size, "-");
        return;
    }
    for (int idx = 0; idx < count; idx += 1) {
        if (idx > 0 && used < size - 1) {
            out[used] = ',';
            used += 1;
        }
        int length = (int)strlen(tags[idx]);
        for (int pos = 0; pos < length && used < size - 1; pos += 1) {
            out[used] = tags[idx][pos];
            used += 1;
        }
    }
    out[used] = '\0';
}

int within_range(int value, int low, int high) {
    return value >= low && value <= high;
}
