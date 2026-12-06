#include "app.h"

#include <ctype.h>

int all_digits(const char *text) {
    int index = 0;
    if (text[0] == '\0') {
        return 0;
    }
    while (text[index] != '\0') {
        if (text[index] < '0' || text[index] > '9') {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int is_leap(int year) {
    if (year % 400 == 0) {
        return 1;
    }
    if (year % 100 == 0) {
        return 0;
    }
    return year % 4 == 0;
}

int days_in_month(int year, int month) {
    int values[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && is_leap(year)) {
        return 29;
    }
    return values[month - 1];
}

const char *parse_id(const char *text, int *out) {
    long long value = 0;
    int index;
    if (!all_digits(text)) {
        return "BAD_ID";
    }
    for (index = 0; text[index] != '\0'; index += 1) {
        value = value * 10 + (text[index] - '0');
        if (value > 999999) {
            return "BAD_ID";
        }
    }
    if (value < 1) {
        return "BAD_ID";
    }
    *out = (int)value;
    return NULL;
}

const char *parse_type(const char *text, char *out) {
    if (strcmp(text, "I") == 0 || strcmp(text, "E") == 0) {
        *out = text[0];
        return NULL;
    }
    return "BAD_TYPE";
}

const char *parse_amount(const char *text, long long *out) {
    long long value = 0;
    int index;
    if (!all_digits(text)) {
        return "BAD_AMOUNT";
    }
    for (index = 0; text[index] != '\0'; index += 1) {
        value = value * 10 + (text[index] - '0');
        if (value > 1000000000LL) {
            return "BAD_AMOUNT";
        }
    }
    if (value < 1) {
        return "BAD_AMOUNT";
    }
    *out = value;
    return NULL;
}

const char *parse_category(const char *text, char *out) {
    int index;
    size_t length = strlen(text);
    if (length == 0 || length > MAX_CATEGORY) {
        return "BAD_CATEGORY";
    }
    if (text[0] < 'a' || text[0] > 'z') {
        return "BAD_CATEGORY";
    }
    for (index = 1; text[index] != '\0'; index += 1) {
        char ch = text[index];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_')) {
            return "BAD_CATEGORY";
        }
    }
    strcpy(out, text);
    return NULL;
}

const char *parse_date(const char *text, int *out) {
    int year;
    int month;
    int day;
    if (strlen(text) != 8 || !all_digits(text)) {
        return "BAD_DATE";
    }
    year = (text[0] - '0') * 1000 + (text[1] - '0') * 100
        + (text[2] - '0') * 10 + (text[3] - '0');
    month = (text[4] - '0') * 10 + (text[5] - '0');
    day = (text[6] - '0') * 10 + (text[7] - '0');
    if (year < 2000 || year > 2099) {
        return "BAD_DATE";
    }
    if (month < 1 || month > 12) {
        return "BAD_DATE";
    }
    if (day < 1 || day > days_in_month(year, month)) {
        return "BAD_DATE";
    }
    *out = year * 10000 + month * 100 + day;
    return NULL;
}

const char *parse_filter_type(const char *text, char *out) {
    if (strcmp(text, "ALL") == 0) {
        *out = 'A';
        return NULL;
    }
    if (strcmp(text, "I") == 0 || strcmp(text, "E") == 0) {
        *out = text[0];
        return NULL;
    }
    return "BAD_FILTER";
}

const char *parse_filter_category(const char *text, char *out) {
    if (strcmp(text, "ALL") == 0) {
        out[0] = '\0';
        return NULL;
    }
    return parse_category(text, out);
}

const char *parse_positive(const char *text, long long *out, const char *code) {
    long long value = 0;
    int index;
    if (!all_digits(text)) {
        return code;
    }
    for (index = 0; text[index] != '\0'; index += 1) {
        value = value * 10 + (text[index] - '0');
        if (value > 1000000000LL) {
            return code;
        }
    }
    if (value < 1) {
        return code;
    }
    *out = value;
    return NULL;
}

int split_line(char *line, char *tokens[], int capacity) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            *cursor = '\0';
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= capacity) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
    }
    return count;
}
