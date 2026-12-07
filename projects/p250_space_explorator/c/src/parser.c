#include "app.h"

int split_tokens(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n') {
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
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\r' && *cursor != '\n') {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int parse_int(const char *text, long long *out) {
    int length = (int)strlen(text);
    if (length == 0) {
        return 0;
    }
    int sign = 1;
    int index = 0;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (index >= length) {
        return 0;
    }
    long long value = 0;
    int digits = 0;
    while (index < length) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        digits += 1;
        index += 1;
    }
    if (digits == 0) {
        return 0;
    }
    *out = sign * value;
    return 1;
}

int parse_range(const char *text, int low, int high, int *out) {
    long long value = 0;
    if (!parse_int(text, &value)) {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_id(const char *text) {
    int length = (int)strlen(text);
    if (length < 1 || length > 16) {
        return 0;
    }
    if (text[0] < 'a' || text[0] > 'z') {
        return 0;
    }
    for (int index = 1; index < length; index += 1) {
        char ch = text[index];
        int alpha = ch >= 'a' && ch <= 'z';
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int valid_name(const char *text) {
    int length = (int)strlen(text);
    if (length < 1 || length > 24) {
        return 0;
    }
    for (int index = 0; index < length; index += 1) {
        char ch = text[index];
        int upper = ch >= 'A' && ch <= 'Z';
        int lower = ch >= 'a' && ch <= 'z';
        int digit = ch >= '0' && ch <= '9';
        if (!upper && !lower && !digit && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

int valid_type(const char *text) {
    return strcmp(text, "planet") == 0 || strcmp(text, "moon") == 0 ||
           strcmp(text, "dwarf") == 0 || strcmp(text, "asteroid") == 0 ||
           strcmp(text, "comet") == 0;
}

int valid_field(const char *text) {
    return strcmp(text, "name") == 0 || strcmp(text, "type") == 0 ||
           strcmp(text, "dist") == 0 || strcmp(text, "radius") == 0 ||
           strcmp(text, "moons") == 0;
}
