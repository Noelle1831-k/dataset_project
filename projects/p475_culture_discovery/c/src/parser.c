#include "app.h"

#include <ctype.h>
#include <limits.h>

void copy_text(char *dest, size_t capacity, const char *source) {
    size_t length = strlen(source);
    if (capacity == 0) {
        return;
    }
    if (length >= capacity) {
        length = capacity - 1;
    }
    memcpy(dest, source, length);
    dest[length] = '\0';
}

int tokenize_line(char *line, char **parts, int max_parts) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < max_parts) {
        while (*cursor != '\0' &&
               isspace((unsigned char)*cursor) != 0) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        parts[count] = cursor;
        count += 1;
        while (*cursor != '\0' &&
               isspace((unsigned char)*cursor) == 0) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool valid_id(const char *text) {
    size_t length = strlen(text);
    size_t i = 0;
    if (length == 0 || length > 20) {
        return false;
    }
    while (i < length) {
        char ch = text[i];
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
              (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
        i += 1;
    }
    return true;
}

bool valid_title(const char *text) {
    size_t length = strlen(text);
    return length > 0 && length <= 40;
}

bool valid_region(const char *text) {
    size_t length = strlen(text);
    size_t i = 0;
    if (length == 0 || length > 20) {
        return false;
    }
    while (i < length) {
        char ch = text[i];
        bool base = (ch >= 'A' && ch <= 'Z') ||
                    (ch >= 'a' && ch <= 'z') ||
                    (ch >= '0' && ch <= '9') || ch == '_';
        if (!base && ch != '-') {
            return false;
        }
        i += 1;
    }
    return true;
}

bool is_kind(const char *text) {
    return strcmp(text, "food") == 0 || strcmp(text, "fashion") == 0 ||
           strcmp(text, "tradition") == 0 || strcmp(text, "music") == 0;
}

bool is_field(const char *text) {
    return strcmp(text, "title") == 0 || strcmp(text, "region") == 0 ||
           strcmp(text, "kind") == 0 || strcmp(text, "quality") == 0 ||
           strcmp(text, "popularity") == 0 || strcmp(text, "visits") == 0;
}

bool parse_integer(const char *text, long long *value) {
    size_t i = 0;
    long long result = 0;
    if (text[0] == '\0') {
        return false;
    }
    if (text[0] == '+') {
        i = 1;
        if (text[1] == '\0') {
            return false;
        }
    } else if (text[0] == '-') {
        return false;
    }
    while (text[i] != '\0') {
        int digit = text[i] - '0';
        if (digit < 0 || digit > 9) {
            return false;
        }
        if (result > (LLONG_MAX - digit) / 10) {
            return false;
        }
        result = result * 10 + digit;
        i += 1;
    }
    *value = result;
    return true;
}

IntResult parse_quality(const char *text) {
    long long value = 0;
    IntResult result;
    if (!parse_integer(text, &value)) {
        result.ok = false;
        result.value = 0;
        result.code = "BAD_INT";
        return result;
    }
    if (value < 0 || value > 100) {
        result.ok = false;
        result.value = 0;
        result.code = "RANGE";
        return result;
    }
    result.ok = true;
    result.value = value;
    result.code = "";
    return result;
}

IntResult parse_visits(const char *text) {
    long long value = 0;
    IntResult result;
    if (!parse_integer(text, &value)) {
        result.ok = false;
        result.value = 0;
        result.code = "BAD_INT";
        return result;
    }
    if (value < 0 || value > 1000000000LL) {
        result.ok = false;
        result.value = 0;
        result.code = "RANGE";
        return result;
    }
    result.ok = true;
    result.value = value;
    result.code = "";
    return result;
}

IntResult parse_count(const char *text, long long upper) {
    long long value = 0;
    IntResult result;
    if (!parse_integer(text, &value)) {
        result.ok = false;
        result.value = 0;
        result.code = "BAD_INT";
        return result;
    }
    if (value < 0 || value > upper) {
        result.ok = false;
        result.value = 0;
        result.code = "RANGE";
        return result;
    }
    result.ok = true;
    result.value = value;
    result.code = "";
    return result;
}

void to_upper(char *text) {
    size_t i = 0;
    while (text[i] != '\0') {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
        i += 1;
    }
}
