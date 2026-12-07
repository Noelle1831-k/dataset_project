#include "app.h"

static const char *WORD_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.-";

int tokenize_line(char *line, char *tokens[], int capacity) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count < capacity) {
            tokens[count] = cursor;
        }
        count += 1;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' && *cursor != '\r' && *cursor != '\n') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        *cursor = '\0';
        cursor += 1;
    }
    if (count > capacity) {
        count = capacity;
    }
    return count;
}

bool is_canonical_uint(const char *text) {
    size_t length = strlen(text);
    if (length == 0) {
        return false;
    }
    size_t index = 0;
    while (index < length) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        index += 1;
    }
    if (length > 1 && text[0] == '0') {
        return false;
    }
    return true;
}

bool parse_unsigned(const char *text, long long limit, long long *out) {
    if (!is_canonical_uint(text)) {
        return false;
    }
    long long value = 0;
    size_t index = 0;
    while (text[index] != '\0') {
        int digit = text[index] - '0';
        if (value > (limit - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
        index += 1;
    }
    if (value > limit) {
        return false;
    }
    *out = value;
    return true;
}

bool parse_id(const char *text, long long *out) {
    long long value = 0;
    if (!parse_unsigned(text, MAX_ID, &value)) {
        return false;
    }
    if (value < 1) {
        return false;
    }
    *out = value;
    return true;
}

bool valid_word(const char *text, int limit) {
    int length = (int)strlen(text);
    if (length < 1 || length > limit) {
        return false;
    }
    int index = 0;
    while (index < length) {
        if (strchr(WORD_CHARS, text[index]) == NULL) {
            return false;
        }
        index += 1;
    }
    return true;
}

bool parse_owner(const char *text) {
    return valid_word(text, MAX_OWNER);
}

bool parse_bounds(const char *low_text, const char *high_text, long long *low, long long *high) {
    long long parsed_low = 0;
    long long parsed_high = 0;
    if (!parse_unsigned(low_text, MAX_BYTES, &parsed_low)) {
        return false;
    }
    if (!parse_unsigned(high_text, MAX_BYTES, &parsed_high)) {
        return false;
    }
    if (parsed_low > parsed_high) {
        return false;
    }
    *low = parsed_low;
    *high = parsed_high;
    return true;
}
