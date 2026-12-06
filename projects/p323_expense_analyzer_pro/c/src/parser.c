#include "app.h"

#include <ctype.h>

static int slice_number(const char *text, int start, int length) {
    int value = 0;
    int i = start;
    while (i < start + length) {
        value = value * 10 + (text[i] - '0');
        i += 1;
    }
    return value;
}

int tokenize_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (cursor != NULL && *cursor != '\0' && count < max_tokens) {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\r' && *cursor != '\n') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        *cursor = '\0';
        cursor += 1;
    }
    return count;
}

void copy_upper(char *dst, const char *src, size_t size) {
    size_t index = 0;
    while (src[index] != '\0' && index + 1 < size) {
        dst[index] = (char)toupper((unsigned char)src[index]);
        index += 1;
    }
    dst[index] = '\0';
}

bool valid_id(const char *text) {
    size_t length = strlen(text);
    size_t index = 0;
    if (length == 0 || length > ID_MAX) {
        return false;
    }
    while (index < length) {
        char ch = text[index];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
        index += 1;
    }
    return true;
}

bool valid_category(const char *text) {
    size_t length = strlen(text);
    size_t index = 0;
    if (length == 0 || length > CAT_MAX) {
        return false;
    }
    while (index < length) {
        if (text[index] < 'a' || text[index] > 'z') {
            return false;
        }
        index += 1;
    }
    return true;
}

bool parse_amount(const char *text, long long *out) {
    long long value = 0;
    size_t index = 0;
    if (text[0] == '\0') {
        return false;
    }
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > AMOUNT_LIMIT) {
            return false;
        }
        index += 1;
    }
    *out = value;
    return true;
}

bool leap_year(int year) {
    if (year % 400 == 0) {
        return true;
    }
    if (year % 100 == 0) {
        return false;
    }
    return year % 4 == 0;
}

int days_in_month(int year, int month) {
    int lengths[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && leap_year(year)) {
        return 29;
    }
    return lengths[month - 1];
}

bool parse_date(const char *text, long long *out) {
    size_t length = strlen(text);
    size_t index = 0;
    int year = 0;
    int month = 0;
    int day = 0;
    if (length != 8) {
        return false;
    }
    while (index < length) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        index += 1;
    }
    year = slice_number(text, 0, 4);
    month = slice_number(text, 4, 2);
    day = slice_number(text, 6, 2);
    if (year < 2000 || year > 2100) {
        return false;
    }
    if (month < 1 || month > 12) {
        return false;
    }
    if (day < 1 || day > days_in_month(year, month)) {
        return false;
    }
    *out = (long long)year * 10000LL + (long long)month * 100LL + (long long)day;
    return true;
}

bool parse_count(const char *text, long long low, long long high, long long *out) {
    long long value = 0;
    size_t index = 0;
    if (text[0] == '\0') {
        return false;
    }
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > high) {
            return false;
        }
        index += 1;
    }
    if (value < low) {
        return false;
    }
    *out = value;
    return true;
}
