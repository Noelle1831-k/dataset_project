#include "app.h"

int tokenize_line(char *line, char tokens[][MAX_TOKEN], int max_tokens) {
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
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < MAX_TOKEN - 1) {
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

int parse_int(const char *text, long long *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    const char *cursor = text;
    int negative = 0;
    if (*cursor == '-') {
        if (*(cursor + 1) == '\0') {
            return 0;
        }
        negative = 1;
        cursor += 1;
    } else if (*cursor == '+') {
        return 0;
    }
    long long value = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return 0;
        }
        int digit = *cursor - '0';
        if (value > (LLONG_MAX - digit) / 10) {
            return 0;
        }
        value = value * 10 + digit;
        cursor += 1;
    }
    *out = negative ? -value : value;
    return 1;
}

int valid_name(const char *name) {
    if (name == NULL) {
        return 0;
    }
    size_t length = strlen(name);
    if (length < 1 || length > 16) {
        return 0;
    }
    char first = name[0];
    if (!((first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z'))) {
        return 0;
    }
    size_t index = 1;
    while (index < length) {
        char ch = name[index];
        int alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int parse_classes(const char *text, int *mask) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    int result = 0;
    const char *cursor = text;
    while (*cursor != '\0') {
        int bit = 0;
        if (*cursor == 'u') {
            bit = 1;
        } else if (*cursor == 'l') {
            bit = 2;
        } else if (*cursor == 'd') {
            bit = 4;
        } else if (*cursor == 's') {
            bit = 8;
        } else {
            return 0;
        }
        if ((result & bit) != 0) {
            return 0;
        }
        result |= bit;
        cursor += 1;
    }
    *mask = result;
    return 1;
}

void classes_text(int mask, char *out) {
    int length = 0;
    if ((mask & 1) != 0) {
        out[length] = 'u';
        length += 1;
    }
    if ((mask & 2) != 0) {
        out[length] = 'l';
        length += 1;
    }
    if ((mask & 4) != 0) {
        out[length] = 'd';
        length += 1;
    }
    if ((mask & 8) != 0) {
        out[length] = 's';
        length += 1;
    }
    out[length] = '\0';
}

int parse_flag(const char *text, int *flag) {
    if (text != NULL && strcmp(text, "0") == 0) {
        *flag = 0;
        return 1;
    }
    if (text != NULL && strcmp(text, "1") == 0) {
        *flag = 1;
        return 1;
    }
    return 0;
}

int valid_password(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t length = strlen(text);
    if (length < 1 || length > 128) {
        return 0;
    }
    size_t index = 0;
    while (index < length) {
        int code = (int)(unsigned char)text[index];
        if (code < 33 || code > 126) {
            return 0;
        }
        index += 1;
    }
    return 1;
}
