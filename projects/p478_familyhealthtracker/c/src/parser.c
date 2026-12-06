#include "app.h"

int split_tokens(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (count < max_tokens) {
            size_t length = (size_t)(cursor - start);
            if (length >= TOKEN_MAX) {
                length = TOKEN_MAX - 1;
            }
            memcpy(tokens[count], start, length);
            tokens[count][length] = '\0';
        }
        count += 1;
    }
    return count;
}

bool is_quit_line(const char *line) {
    const char *left = line;
    const char *right = line + strlen(line);
    while (left < right && isspace((unsigned char)*left)) {
        left += 1;
    }
    while (right > left && isspace((unsigned char)*(right - 1))) {
        right -= 1;
    }
    return (right - left) == 4 && strncmp(left, "QUIT", 4) == 0;
}

bool is_member_id(const char *text) {
    size_t length = strlen(text);
    size_t i = 0;
    if (length < 1 || length > 16) {
        return false;
    }
    if (strcmp(text, "ALL") == 0 || strcmp(text, "TOP") == 0) {
        return false;
    }
    while (i < length) {
        if (!isalnum((unsigned char)text[i]) && text[i] != '_') {
            return false;
        }
        i += 1;
    }
    return true;
}

bool is_event_id(const char *text) {
    size_t length = strlen(text);
    size_t i = 0;
    if (length < 1 || length > 12) {
        return false;
    }
    while (i < length) {
        if (!isalnum((unsigned char)text[i]) && text[i] != '_') {
            return false;
        }
        i += 1;
    }
    return true;
}

bool is_person_name(const char *text) {
    size_t length = strlen(text);
    size_t i = 1;
    if (length < 1 || length > 16) {
        return false;
    }
    if (!isalpha((unsigned char)text[0])) {
        return false;
    }
    while (i < length) {
        if (!isalnum((unsigned char)text[i]) && text[i] != '_' && text[i] != '-') {
            return false;
        }
        i += 1;
    }
    return true;
}

bool parse_int_text(const char *text, int *value) {
    const char *digits = text;
    size_t length = 0;
    size_t i = 0;
    if (*digits == '+' || *digits == '-') {
        digits += 1;
    }
    length = strlen(digits);
    if (length < 1 || length > 9) {
        return false;
    }
    while (i < length) {
        if (digits[i] < '0' || digits[i] > '9') {
            return false;
        }
        i += 1;
    }
    *value = (int)strtol(text, NULL, 10);
    return true;
}
