#include "app.h"

static int ascii_letter(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

static int ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static int hex_value(char ch) {
    if (ch >= '0' && ch <= '9') {
        return ch - '0';
    }
    if (ch >= 'a' && ch <= 'f') {
        return ch - 'a' + 10;
    }
    if (ch >= 'A' && ch <= 'F') {
        return ch - 'A' + 10;
    }
    return -1;
}

void clean_line(char *line) {
    size_t begin = 0;
    size_t end = strlen(line);
    while (begin < end && (line[begin] == ' ' || line[begin] == '\t' || line[begin] == '\r' || line[begin] == '\n')) {
        begin += 1;
    }
    while (end > begin && (line[end - 1] == ' ' || line[end - 1] == '\t' || line[end - 1] == '\r' || line[end - 1] == '\n')) {
        end -= 1;
    }
    if (begin > 0) {
        memmove(line, line + begin, end - begin);
    }
    line[end - begin] = '\0';
}

int split_tokens(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t') {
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
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t') {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

void uppercase(char *text) {
    size_t index = 0;
    while (text[index] != '\0') {
        if (text[index] >= 'a' && text[index] <= 'z') {
            text[index] = (char)(text[index] - 'a' + 'A');
        }
        index += 1;
    }
}

int parse_int(const char *text, long *value) {
    size_t index = 0;
    int negative = 0;
    long result = 0;
    if (text[0] == '\0') {
        return 0;
    }
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (text[index] == '\0') {
        return 0;
    }
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        result = result * 10 + (ch - '0');
        if (result > 1000000) {
            return 0;
        }
        index += 1;
    }
    *value = negative ? -result : result;
    return 1;
}

int in_range(long value, long low, long high) {
    return value >= low && value <= high;
}

int valid_id(const char *text) {
    size_t length = strlen(text);
    size_t index = 0;
    if (length < 1 || length > 16) {
        return 0;
    }
    while (index < length) {
        char ch = text[index];
        if (!ascii_letter(ch) && !ascii_digit(ch) && ch != '_') {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int valid_name(const char *text) {
    size_t length = strlen(text);
    size_t index = 0;
    if (length < 1 || length > 24) {
        return 0;
    }
    while (index < length) {
        char ch = text[index];
        if (!ascii_letter(ch) && !ascii_digit(ch) && ch != '_' && ch != '-') {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int parse_hex(const char *text, int *r, int *g, int *b) {
    int values[3];
    int part = 0;
    size_t cursor = 1;
    if (strlen(text) != 7 || text[0] != '#') {
        return 0;
    }
    while (part < 3) {
        int high = hex_value(text[cursor]);
        int low = hex_value(text[cursor + 1]);
        if (high < 0 || low < 0) {
            return 0;
        }
        values[part] = high * 16 + low;
        cursor += 2;
        part += 1;
    }
    *r = values[0];
    *g = values[1];
    *b = values[2];
    return 1;
}

void format_hex(int r, int g, int b, char *out, size_t cap) {
    snprintf(out, cap, "#%02X%02X%02X", r, g, b);
}
