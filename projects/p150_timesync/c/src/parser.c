// Line tokenizer and strict decimal integer parsing helpers.

#include "app.h"

static bool space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

char *trim_line(char *text) {
    char *begin = text;
    while (*begin != '\0' && space_char(*begin)) {
        begin += 1;
    }
    char *end = begin + strlen(begin);
    while (end > begin && space_char(end[-1])) {
        end -= 1;
    }
    *end = '\0';
    return begin;
}

int tokenize(char *line, char **parts, int max_parts) {
    char *body = trim_line(line);
    int count = 0;
    char *cursor = body;
    while (*cursor != '\0' && count < max_parts) {
        while (*cursor == ' ' || *cursor == '\t') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        parts[count] = cursor;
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

bool parse_int(const char *text, int *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int i = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        i = 1;
    }
    if (text[i] == '\0') {
        return false;
    }
    long long value = 0;
    for (; text[i] != '\0'; i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        value = value * 10 + (text[i] - '0');
        if (value > INT_LIMIT) {
            return false;
        }
    }
    *out = (int)(negative ? -value : value);
    return true;
}

bool parse_uint(const char *text, int *out) {
    int value = 0;
    if (!parse_int(text, &value)) {
        return false;
    }
    if (value <= 0) {
        return false;
    }
    *out = value;
    return true;
}

bool valid_title(const char *title) {
    size_t length = strlen(title);
    if (length == 0 || length > 64) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        if ((unsigned char)title[i] < 32) {
            return false;
        }
    }
    return true;
}

void join_title(char **parts, int nparts, int head, char *out, size_t cap) {
    out[0] = '\0';
    size_t used = 0;
    for (int i = head; i < nparts; i += 1) {
        if (i > head) {
            if (used + 1 < cap) {
                out[used] = ' ';
                used += 1;
            }
        }
        size_t piece = strlen(parts[i]);
        if (used + piece >= cap) {
            piece = cap - used - 1;
        }
        if (piece > 0) {
            memcpy(out + used, parts[i], piece);
            used += piece;
        }
    }
    out[used] = '\0';
}

void to_lower_copy(const char *text, char *out, size_t cap) {
    size_t i = 0;
    while (text[i] != '\0' && i + 1 < cap) {
        char ch = text[i];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch - 'A' + 'a');
        }
        out[i] = ch;
        i += 1;
    }
    out[i] = '\0';
}

bool text_contains_ci(const char *hay, const char *needle) {
    size_t hlen = strlen(hay);
    size_t nlen = strlen(needle);
    if (nlen == 0) {
        return true;
    }
    if (nlen > hlen) {
        return false;
    }
    for (size_t i = 0; i + nlen <= hlen; i += 1) {
        size_t j = 0;
        while (j < nlen) {
            char a = hay[i + j];
            char b = needle[j];
            if (a >= 'A' && a <= 'Z') {
                a = (char)(a - 'A' + 'a');
            }
            if (b >= 'A' && b <= 'Z') {
                b = (char)(b - 'A' + 'a');
            }
            if (a != b) {
                break;
            }
            j += 1;
        }
        if (j == nlen) {
            return true;
        }
    }
    return false;
}
