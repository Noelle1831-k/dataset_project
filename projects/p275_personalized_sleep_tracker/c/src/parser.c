#include "app.h"

static const char *CHRONO_NAMES[3] = {"early", "neutral", "night"};
static const char *FIELD_NAMES[6] = {"bed", "wake", "quality", "caffeine", "exercise", "date"};
static const char *SORT_NAMES[4] = {"date", "dur", "quality", "score"};
static const char *ORDER_NAMES[2] = {"asc", "desc"};

static int valid_chars(const char *text, const char *allowed, size_t low, size_t high) {
    size_t length = strlen(text);
    size_t index = 0;
    if (length < low || length > high) {
        return 0;
    }
    while (index < length) {
        if (strchr(allowed, text[index]) == NULL) {
            return 0;
        }
        index += 1;
    }
    return 1;
}

static int lookup_name(const char *text, const char *const *names, int count, int *out) {
    int index = 0;
    while (index < count) {
        if (strcmp(text, names[index]) == 0) {
            *out = index;
            return 1;
        }
        index += 1;
    }
    return 0;
}

int tokenize(char *line, char **toks, int max_tokens) {
    int count = 0;
    char *scan = line;
    while (*scan != '\0') {
        while (*scan != '\0' && isspace((unsigned char)*scan)) {
            scan += 1;
        }
        if (*scan == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        toks[count] = scan;
        count += 1;
        while (*scan != '\0' && !isspace((unsigned char)*scan)) {
            scan += 1;
        }
        if (*scan != '\0') {
            *scan = '\0';
            scan += 1;
        }
    }
    return count;
}

int parse_int(const char *text, int *out) {
    size_t start = 0;
    size_t scan = 0;
    int sign = 1;
    long long value = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        start = 1;
        if (text[1] == '\0') {
            return 0;
        }
    }
    scan = start;
    while (text[scan] != '\0') {
        char ch = text[scan];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000) {
            return 0;
        }
        scan += 1;
    }
    value *= sign;
    if (value < -100000 || value > 100000) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_uid(const char *text, char *out) {
    if (!valid_chars(text, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_", 1, 16)) {
        return 0;
    }
    snprintf(out, UID_LEN, "%s", text);
    return 1;
}

int parse_name(const char *text, char *out) {
    if (!valid_chars(text, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.-", 1, 24)) {
        return 0;
    }
    snprintf(out, NAME_LEN, "%s", text);
    return 1;
}

int parse_date(const char *text, char *out) {
    char year_text[5];
    char month_text[3];
    char day_text[3];
    int year = 0;
    int month = 0;
    int day = 0;
    if (strlen(text) != 10 || text[4] != '-' || text[7] != '-') {
        return 0;
    }
    memcpy(year_text, text, 4);
    year_text[4] = '\0';
    memcpy(month_text, text + 5, 2);
    month_text[2] = '\0';
    memcpy(day_text, text + 8, 2);
    day_text[2] = '\0';
    if (!parse_int(year_text, &year) || !parse_int(month_text, &month) ||
        !parse_int(day_text, &day)) {
        return 0;
    }
    if (year < 1900 || year > 2100) {
        return 0;
    }
    if (month < 1 || month > 12) {
        return 0;
    }
    if (day < 1 || day > 31) {
        return 0;
    }
    memcpy(out, text, DATE_LEN);
    return 1;
}

int parse_chrono(const char *text, int *out) {
    return lookup_name(text, CHRONO_NAMES, 3, out);
}

int parse_field(const char *text, int *out) {
    int index = 0;
    if (!lookup_name(text, FIELD_NAMES, 6, &index)) {
        return 0;
    }
    *out = index + 1;
    return 1;
}

int parse_sort(const char *text, int *out) {
    return lookup_name(text, SORT_NAMES, 4, out);
}

int parse_order(const char *text, int *out) {
    return lookup_name(text, ORDER_NAMES, 2, out);
}

int clamp_value(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
