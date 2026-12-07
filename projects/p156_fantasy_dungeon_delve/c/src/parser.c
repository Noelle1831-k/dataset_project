#include "app.h"

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

int tokenize_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return -1;
        }
        int length = 0;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            if (length >= MAX_TOKEN - 1) {
                return -1;
            }
            tokens[count][length] = *cursor;
            length += 1;
            cursor += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

int parse_int(const char *text, long long *value) {
    if (text == NULL || *text == '\0') {
        return 0;
    }
    const char *cursor = text;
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
    long long result = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return 0;
        }
        if (result > 100000000000000LL) {
            return 0;
        }
        result = result * 10 + (*cursor - '0');
        if (result > 1000000000000000LL) {
            return 0;
        }
        cursor += 1;
    }
    *value = sign * result;
    return 1;
}

int is_identifier(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ID) {
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = text[index];
        int alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

int valid_status(const char *text) {
    return strcmp(text, "unexplored") == 0 || strcmp(text, "cleared") == 0
        || strcmp(text, "failed") == 0;
}

const char *status_name(int status) {
    if (status == STATUS_CLEARED) {
        return "cleared";
    }
    if (status == STATUS_FAILED) {
        return "failed";
    }
    return "unexplored";
}

void copy_id(char *destination, const char *source) {
    size_t length = strlen(source);
    if (length > MAX_ID) {
        length = MAX_ID;
    }
    memcpy(destination, source, length);
    destination[length] = '\0';
}

void ascii_lower(char *text) {
    for (size_t index = 0; text[index] != '\0'; index += 1) {
        if (text[index] >= 'A' && text[index] <= 'Z') {
            text[index] = (char)(text[index] + 32);
        }
    }
}
