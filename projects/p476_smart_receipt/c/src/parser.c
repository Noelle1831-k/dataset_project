#include "app.h"

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
        if (count < max_tokens) {
            tokens[count] = start;
        }
        count++;
    }
    return count;
}

bool parse_id(const char *tok, char *out) {
    int len = (int)strlen(tok);
    if (len < 1 || len > MAX_ID_LEN) {
        return false;
    }
    for (int i = 0; i < len; i++) {
        char ch = tok[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    strcpy(out, tok);
    return true;
}

bool parse_name(const char *tok, int limit, char *out) {
    int len = (int)strlen(tok);
    if (len < 1 || len > limit) {
        return false;
    }
    for (int i = 0; i < len; i++) {
        int code = (int)tok[i];
        if (code < 33 || code > 126) {
            return false;
        }
    }
    strcpy(out, tok);
    return true;
}

bool parse_category(const char *tok, bool allow_star, char *out) {
    if (allow_star && strcmp(tok, "*") == 0) {
        strcpy(out, "*");
        return true;
    }
    return parse_name(tok, MAX_CAT_LEN, out);
}

bool parse_int(const char *tok, long long low, long long high, long long *out) {
    int len = (int)strlen(tok);
    int start = (len > 0 && tok[0] == '-') ? 1 : 0;
    if (start >= len) {
        return false;
    }
    int digits = len - start;
    if (digits > 9) {
        return false;
    }
    for (int i = start; i < len; i++) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    long long value = atoll(tok);
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

int days_in_month(int year, int month) {
    if (month == 2) {
        bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
        return leap ? 29 : 28;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11) {
        return 30;
    }
    return 31;
}

bool parse_date(const char *tok, long long *out) {
    if (strlen(tok) != 8) {
        return false;
    }
    for (int i = 0; i < 8; i++) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    long long packed = atoll(tok);
    int year = (int)(packed / 10000);
    int month = (int)((packed / 100) % 100);
    int day = (int)(packed % 100);
    if (year < 1970 || year > 2100 || month < 1 || month > 12) {
        return false;
    }
    if (day < 1 || day > days_in_month(year, month)) {
        return false;
    }
    *out = packed;
    return true;
}

bool parse_amount(const char *tok, bool allow_zero, long long *out) {
    long long low = allow_zero ? 0 : 1;
    return parse_int(tok, low, MAX_AMOUNT, out);
}

void format_date(long long value, char *out) {
    sprintf(out, "%04lld%02lld%02lld", value / 10000,
            (value / 100) % 100, value % 100);
}
