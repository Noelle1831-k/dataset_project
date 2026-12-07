#include "app.h"

int split_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n\v\f");
    while (token != NULL) {
        if (count < max_tokens) {
            tokens[count] = token;
        }
        count += 1;
        token = strtok(NULL, " \t\r\n\v\f");
    }
    return count;
}

bool parse_integer(const char *text, int *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    const char *cursor = text;
    bool negative = false;
    if (cursor[0] == '+' || cursor[0] == '-') {
        negative = cursor[0] == '-';
        cursor += 1;
        if (cursor[0] == '\0') {
            return false;
        }
    }
    long long number = 0;
    while (cursor[0] != '\0') {
        if (cursor[0] < '0' || cursor[0] > '9') {
            return false;
        }
        number = number * 10 + (cursor[0] - '0');
        if (number > 2147483647LL) {
            return false;
        }
        cursor += 1;
    }
    int parsed = (int)number;
    if (negative) {
        parsed = -parsed;
    }
    *value = parsed;
    return true;
}

bool valid_id(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > MAX_ID) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        char current = text[index];
        bool alpha = (current >= 'A' && current <= 'Z') ||
                     (current >= 'a' && current <= 'z');
        bool digit = current >= '0' && current <= '9';
        if (!alpha && !digit && current != '_' && current != '-') {
            return false;
        }
    }
    return true;
}

bool valid_text(const char *text, int limit) {
    int length = (int)strlen(text);
    if (length < 1 || length > limit) {
        return false;
    }
    for (int index = 0; index < length; index += 1) {
        int code = (int)text[index];
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

void lower_copy(const char *source, char *target, size_t capacity) {
    size_t index = 0;
    if (capacity == 0) {
        return;
    }
    while (source[index] != '\0' && index + 1 < capacity) {
        char current = source[index];
        if (current >= 'A' && current <= 'Z') {
            target[index] = (char)(current - 'A' + 'a');
        } else {
            target[index] = current;
        }
        index += 1;
    }
    target[index] = '\0';
}

bool contains_text(const char *haystack, const char *needle) {
    char lowered[MAX_TITLE + 1];
    lower_copy(haystack, lowered, sizeof(lowered));
    return strstr(lowered, needle) != NULL;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}
