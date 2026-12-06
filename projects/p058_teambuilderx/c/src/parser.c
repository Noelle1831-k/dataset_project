#include "app.h"
#include <ctype.h>

int tokenize_line(char *line, char **tokens, int max_tokens) {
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
            break;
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

bool parse_long(const char *token, long long *value) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (token[start] == '\0') {
        return false;
    }
    unsigned long long limit = negative
        ? 9223372036854775808ULL
        : 9223372036854775807ULL;
    unsigned long long accumulator = 0;
    for (size_t index = start; token[index] != '\0'; index += 1) {
        if (token[index] < '0' || token[index] > '9') {
            return false;
        }
        unsigned long long digit =
            (unsigned long long)(token[index] - '0');
        if (accumulator > (limit - digit) / 10ULL) {
            return false;
        }
        accumulator = accumulator * 10ULL + digit;
    }
    if (negative && accumulator > 0) {
        if (accumulator == 9223372036854775808ULL) {
            *value = (-9223372036854775807LL - 1LL);
        } else {
            *value = -(long long)accumulator;
        }
    } else {
        *value = (long long)accumulator;
    }
    return true;
}

bool valid_token(const char *value, size_t limit) {
    if (value == NULL) {
        return false;
    }
    size_t length = strlen(value);
    return length >= 1 && length <= limit;
}

bool valid_id(const char *value) {
    return valid_token(value, ID_LEN - 1);
}

bool valid_name(const char *value) {
    return valid_token(value, NAME_LEN - 1);
}

bool valid_sport(const char *value) {
    return valid_token(value, SPORT_LEN - 1);
}

bool valid_position(const char *value) {
    return strcmp(value, "GK") == 0 || strcmp(value, "DEF") == 0 ||
           strcmp(value, "MID") == 0 || strcmp(value, "FWD") == 0;
}

int position_bonus(const char *value) {
    if (strcmp(value, "GK") == 0) {
        return 3;
    }
    if (strcmp(value, "DEF") == 0) {
        return 5;
    }
    if (strcmp(value, "MID") == 0) {
        return 4;
    }
    if (strcmp(value, "FWD") == 0) {
        return 6;
    }
    return 0;
}

void copy_text(char *target, size_t capacity, const char *source) {
    if (capacity == 0) {
        return;
    }
    size_t length = strlen(source);
    if (length >= capacity) {
        length = capacity - 1;
    }
    memcpy(target, source, length);
    target[length] = '\0';
}

void to_upper(char *value) {
    for (size_t index = 0; value[index] != '\0'; index += 1) {
        if (value[index] >= 'a' && value[index] <= 'z') {
            value[index] = (char)(value[index] - 'a' + 'A');
        }
    }
}

void print_error(const char *code) {
    printf("ERR %s\n", code);
}
