#include "app.h"

char *trim_text(char *text) {
    char *begin = text;
    while (*begin != '\0' && isspace((unsigned char)*begin)) {
        begin += 1;
    }
    char *end = begin + strlen(begin);
    while (end > begin && isspace((unsigned char)end[-1])) {
        end -= 1;
    }
    *end = '\0';
    return begin;
}

void upper_copy(const char *source, char *target, int max_length) {
    int index = 0;
    while (source[index] != '\0' && index < max_length - 1) {
        target[index] = (char)toupper((unsigned char)source[index]);
        index += 1;
    }
    target[index] = '\0';
}

int tokenize(char *line, char tokens[MAX_TOKENS][TOKEN_MAX]) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < MAX_TOKENS) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && isspace((unsigned char)*cursor) == 0) {
            if (length < TOKEN_MAX - 1) {
                tokens[count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

bool parse_integer(const char *text, int low, int high, int *value, char *error) {
    if (text == NULL || *text == '\0') {
        strcpy(error, "BAD_INT");
        return false;
    }
    const char *digits = text;
    if (*digits == '+' || *digits == '-') {
        digits += 1;
    }
    if (*digits == '\0') {
        strcpy(error, "BAD_INT");
        return false;
    }
    int digit_count = 0;
    const char *cursor = digits;
    while (*cursor != '\0') {
        if (isdigit((unsigned char)*cursor) == 0) {
            strcpy(error, "BAD_INT");
            return false;
        }
        digit_count += 1;
        cursor += 1;
    }
    if (digit_count > 12) {
        strcpy(error, "RANGE");
        return false;
    }
    long long parsed = strtoll(text, NULL, 10);
    if (parsed < low || parsed > high) {
        strcpy(error, "RANGE");
        return false;
    }
    *value = (int)parsed;
    return true;
}

bool parse_identifier(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 16) {
        return false;
    }
    if (isalpha((unsigned char)text[0]) == 0) {
        return false;
    }
    for (size_t index = 1; index < length; index += 1) {
        char ch = text[index];
        if (isalnum((unsigned char)ch) == 0 && ch != '_') {
            return false;
        }
    }
    return true;
}

bool parse_style(const char *text, int *value, char *error) {
    return parse_integer(text, 0, 2, value, error);
}

int parse_scaled_span(int size, int scale) {
    int span = (size * scale) / 100;
    return span > 0 ? span : 1;
}

bool clip_interval(int start, int span, int limit, int *lo, int *hi) {
    *lo = start > 0 ? start : 0;
    int last = start + span - 1;
    *hi = last < limit - 1 ? last : limit - 1;
    return *lo <= *hi;
}
