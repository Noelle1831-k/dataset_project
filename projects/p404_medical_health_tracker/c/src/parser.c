#include "app.h"

#include <ctype.h>
#include <errno.h>

bool is_integer(const char *token) {
    size_t index = 0;
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    if (token[0] == '+' || token[0] == '-') {
        index = 1;
    }
    if (token[index] == '\0') {
        return false;
    }
    while (token[index] != '\0') {
        if (!isdigit((unsigned char)token[index])) {
            return false;
        }
        index += 1;
    }
    return true;
}

bool parse_integer(const char *token, long long *value) {
    char *end = NULL;
    long long parsed = 0;
    if (!is_integer(token)) {
        return false;
    }
    errno = 0;
    parsed = strtoll(token, &end, 10);
    if (errno == ERANGE || end == NULL || end[0] != '\0') {
        return false;
    }
    *value = parsed;
    return true;
}

int days_in_month(int year, int month) {
    static const int table[12] = {31, 28, 31, 30, 31, 30,
                                  31, 31, 30, 31, 30, 31};
    bool leap = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    if (month == 2 && leap) {
        return 29;
    }
    return table[month - 1];
}

bool parse_date(const char *token, long long *value) {
    long long parsed = 0;
    int year = 0;
    int month = 0;
    int day = 0;
    if (!parse_integer(token, &parsed)) {
        return false;
    }
    if (parsed < 19000101LL || parsed > 29991231LL) {
        return false;
    }
    year = (int)(parsed / 10000LL);
    month = (int)((parsed / 100LL) % 100LL);
    day = (int)(parsed % 100LL);
    if (month < 1 || month > 12 || day < 1) {
        return false;
    }
    if (day > days_in_month(year, month)) {
        return false;
    }
    *value = parsed;
    return true;
}

bool parse_bounded(const char *token, long long low, long long high,
                   long long *value) {
    long long parsed = 0;
    if (!parse_integer(token, &parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}

int split_line(char *line, char **tokens, int capacity) {
    int count = 0;
    char *cursor = line;
    while (cursor != NULL && cursor[0] != '\0') {
        while (cursor[0] != '\0' &&
               isspace((unsigned char)cursor[0])) {
            cursor += 1;
        }
        if (cursor[0] == '\0') {
            break;
        }
        if (count >= capacity) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (cursor[0] != '\0' &&
               !isspace((unsigned char)cursor[0])) {
            cursor += 1;
        }
        if (cursor[0] != '\0') {
            cursor[0] = '\0';
            cursor += 1;
        }
    }
    return count;
}

int field_index(const char *token) {
    if (strcmp(token, "steps") == 0) {
        return FIELD_STEPS;
    }
    if (strcmp(token, "sleep") == 0) {
        return FIELD_SLEEP;
    }
    if (strcmp(token, "calories") == 0) {
        return FIELD_CALORIES;
    }
    if (strcmp(token, "stress") == 0) {
        return FIELD_STRESS;
    }
    return -1;
}
