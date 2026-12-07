#include "app.h"

static bool is_blank(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int parse_line(const char *line, Tokens *tokens) {
    tokens->count = 0;
    int index = 0;
    while (line[index] != '\0') {
        while (is_blank(line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        if (tokens->count >= MAX_TOKENS) {
            return 0;
        }
        int length = 0;
        while (line[index] != '\0' && !is_blank(line[index])) {
            if (length < MAX_TOKEN - 1) {
                tokens->text[tokens->count][length] = line[index];
                length += 1;
            }
            index += 1;
        }
        tokens->text[tokens->count][length] = '\0';
        tokens->count += 1;
    }
    return 1;
}

bool parse_int(const char *text, long *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int index = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[1] == '\0') {
            return false;
        }
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    long value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000L) {
            return false;
        }
        index += 1;
    }
    *out = value * sign;
    return true;
}

bool parse_ranged(const char *text, int low, int high, int *out) {
    long value = 0;
    if (!parse_int(text, &value)) {
        return false;
    }
    if (value < (long)low || value > (long)high) {
        return false;
    }
    *out = (int)value;
    return true;
}

char parse_team(const char *text) {
    if (text == NULL || text[1] != '\0') {
        return 0;
    }
    char tag = text[0];
    if (tag >= 'a' && tag <= 'z') {
        tag = (char)(tag - 32);
    }
    if (tag != 'A' && tag != 'B') {
        return 0;
    }
    return tag;
}

bool valid_id(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > 16) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = text[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (letter || digit || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

void to_upper(char *dst, const char *src) {
    size_t i = 0;
    while (src[i] != '\0') {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            dst[i] = (char)(ch - 32);
        } else {
            dst[i] = ch;
        }
        i += 1;
    }
    dst[i] = '\0';
}
