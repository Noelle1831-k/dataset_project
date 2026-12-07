#include "app.h"
#include <ctype.h>

int split_line(char *line, char *command, char **args, int max_args) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    if (token == NULL) {
        command[0] = '\0';
        return 0;
    }
    int pos = 0;
    while (token[pos] != '\0' && pos + 1 < 32) {
        command[pos] = (char)toupper(token[pos]);
        pos += 1;
    }
    command[pos] = '\0';
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        if (count < max_args) {
            args[count] = token;
        }
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

bool parse_uint(const char *text, int low, int high, int *out) {
    long long value = 0;
    const char *cursor = text;
    if (*cursor == '\0') {
        return false;
    }
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return false;
        }
        value = value * 10 + (*cursor - '0');
        if (value > high) {
            return false;
        }
        cursor += 1;
    }
    if (value < low) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool parse_day(const char *text, int *out) {
    return parse_uint(text, 1, 31, out);
}

bool parse_amount(const char *text, int *out) {
    return parse_uint(text, 0, 999999999, out);
}

bool parse_kind(const char *text, char *out, size_t cap) {
    size_t index = 0;
    while (text[index] != '\0' && index + 1 < cap) {
        out[index] = (char)toupper(text[index]);
        index += 1;
    }
    out[index] = '\0';
    return strcmp(out, "INCOME") == 0 || strcmp(out, "EXPENSE") == 0;
}

bool valid_token(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 24) {
        return false;
    }
    if (!isalpha((unsigned char)text[0])) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        char letter = text[index];
        if (!(isalnum((unsigned char)letter) || letter == '_' || letter == '-')) {
            return false;
        }
    }
    return true;
}

bool valid_id(const char *text) {
    return valid_token(text);
}

bool valid_category(const char *text) {
    return valid_token(text);
}
