#include "app.h"

static int is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return 1;
    }
    if (ch == '\f' || ch == '\v') {
        return 1;
    }
    return 0;
}

void trim_line(char *text) {
    int begin = 0;
    int end = (int)strlen(text);
    while (begin < end && is_space_char(text[begin])) {
        begin += 1;
    }
    while (end > begin && is_space_char(text[end - 1])) {
        end -= 1;
    }
    if (begin > 0) {
        memmove(text, text + begin, (size_t)(end - begin));
    }
    text[end - begin] = '\0';
}

int tokenize_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    const char *cursor = line;
    int count = 0;
    while (*cursor != '\0') {
        int length = 0;
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            if (count < max_tokens && length < MAX_TOKEN - 1) {
                tokens[count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        if (count < max_tokens) {
            tokens[count][length] = '\0';
            count += 1;
        }
    }
    return count;
}

int is_unsigned_token(const char *token) {
    int index = 0;
    if (token[0] == '\0') {
        return 0;
    }
    while (token[index] != '\0') {
        if (token[index] < '0' || token[index] > '9') {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int parse_int(const char *token, int low, int high, int *out) {
    const char *body = token;
    int sign = 1;
    long long value = 0;
    if (*body == '-') {
        sign = -1;
        body += 1;
    } else if (*body == '+') {
        body += 1;
    }
    if (!is_unsigned_token(body)) {
        return 0;
    }
    while (*body != '\0') {
        if (value < 1000000000LL) {
            value = value * 10 + (long long)(*body - '0');
        }
        body += 1;
    }
    if (sign < 0) {
        value = -value;
    }
    if (value < (long long)low || value > (long long)high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_command(const char *token) {
    static const char *NAMES[] = {
        "INIT", "BUILD", "TRAIN", "TICK", "RAID",
        "UNDO", "QUERY", "RANK", "STATS", "QUIT"
    };
    char upper[MAX_TOKEN];
    int length = 0;
    int index = 0;
    while (token[length] != '\0' && length < MAX_TOKEN - 1) {
        char ch = token[length];
        if (ch >= 'a' && ch <= 'z') {
            upper[length] = (char)(ch - 32);
        } else {
            upper[length] = ch;
        }
        length += 1;
    }
    upper[length] = '\0';
    while (index < 10) {
        if (strcmp(upper, NAMES[index]) == 0) {
            return index;
        }
        index += 1;
    }
    return CMD_NONE;
}

void lower_token(const char *src, char *dst, int cap) {
    int index = 0;
    if (cap <= 0) {
        return;
    }
    while (src[index] != '\0' && index < cap - 1) {
        char ch = src[index];
        if (ch >= 'A' && ch <= 'Z') {
            dst[index] = (char)(ch + 32);
        } else {
            dst[index] = ch;
        }
        index += 1;
    }
    dst[index] = '\0';
}
