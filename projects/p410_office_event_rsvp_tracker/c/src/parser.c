#include "app.h"

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

int read_line(FILE *input, char **buffer, size_t *cap) {
    size_t length = 0;
    int ch;
    if (*buffer == NULL || *cap == 0) {
        *cap = 128;
        *buffer = (char *)malloc(*cap);
        if (*buffer == NULL) {
            return -1;
        }
    }
    while ((ch = fgetc(input)) != EOF) {
        if (ch == '\n') {
            (*buffer)[length] = '\0';
            return (int)length;
        }
        if (length + 1 >= *cap) {
            size_t next = *cap * 2;
            char *grown = (char *)realloc(*buffer, next);
            if (grown == NULL) {
                return -1;
            }
            *buffer = grown;
            *cap = next;
        }
        (*buffer)[length] = (char)ch;
        length += 1;
    }
    if (length == 0) {
        return -1;
    }
    (*buffer)[length] = '\0';
    return (int)length;
}

int split_tokens(char *line, char **parts, int cap) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count < cap) {
            parts[count] = cursor;
        }
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
        count += 1;
    }
    return count > cap ? cap : count;
}

int is_blank(const char *line) {
    const char *cursor = line;
    while (*cursor != '\0') {
        if (*cursor != ' ' && *cursor != '\t' && *cursor != '\r') {
            return 0;
        }
        cursor += 1;
    }
    return 1;
}

bool is_name_token(const char *text, int limit) {
    int length = (int)strlen(text);
    if (length == 0 || length > limit) {
        return false;
    }
    int count = 0;
    for (int i = 0; i < length; i += 1) {
        char ch = text[i];
        bool low = ch >= 'a' && ch <= 'z';
        bool up = ch >= 'A' && ch <= 'Z';
        bool dig = ch >= '0' && ch <= '9';
        if (low || up || dig || ch == '_') {
            count += 1;
        } else {
            return false;
        }
    }
    return count > 0;
}

int digit_count(const char *text, int start) {
    int k = start;
    while (text[k] != '\0') {
        if (text[k] < '0' || text[k] > '9') {
            break;
        }
        k += 1;
    }
    return k - start;
}

bool parse_int(const char *text, long long low, long long high, long long *out) {
    int length = (int)strlen(text);
    if (length == 0 || length > 14) {
        return false;
    }
    int start = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start >= length) {
        return false;
    }
    int digits = digit_count(text, start);
    if (digits != length - start) {
        return false;
    }
    long long value = 0;
    for (int index = start; index < length; index += 1) {
        value = value * 10 + (text[index] - '0');
        if (value > 1000000000000LL) {
            return false;
        }
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

const char *status_name(int index) {
    if (index == STATUS_YES) {
        return "YES";
    }
    if (index == STATUS_NO) {
        return "NO";
    }
    if (index == STATUS_MAYBE) {
        return "MAYBE";
    }
    return "PENDING";
}

int status_index(const char *text) {
    const char *names[4] = {"YES", "NO", "MAYBE", "PENDING"};
    for (int index = 0; index < 4; index += 1) {
        if (strcmp(text, names[index]) == 0) {
            return index;
        }
    }
    return -1;
}

int parse_status(const char *text, bool allow_pending) {
    int index = status_index(text);
    if (index < 0) {
        return -1;
    }
    if (index == STATUS_PENDING && !allow_pending) {
        return -1;
    }
    return index;
}
