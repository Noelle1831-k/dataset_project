#include "app.h"

static int parse_choice(const char *text, const char *const *choices, int count) {
    if (text == NULL) {
        return 0;
    }
    for (int i = 0; i < count; i++) {
        if (strcmp(text, choices[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int tokenize_line(char *line, char tokens[MAX_TOKENS][TOKEN_LEN]) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n') {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        int len = 0;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' && *cursor != '\r' && *cursor != '\n') {
            if (len < TOKEN_LEN - 1) {
                tokens[count][len] = *cursor;
                len++;
            }
            cursor++;
        }
        tokens[count][len] = '\0';
        count++;
        if (count >= MAX_TOKENS) {
            break;
        }
    }
    return count;
}

int parse_int(const char *text, int low, int high, int *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    int index = 0;
    int sign = 1;
    if (text[0] == '+') {
        index = 1;
    } else if (text[0] == '-') {
        sign = -1;
        index = 1;
    }
    int digits = 0;
    long long value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        digits++;
        if (digits > 12) {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        index++;
    }
    if (digits == 0) {
        return 0;
    }
    value = value * (long long)sign;
    if (value < (long long)low || value > (long long)high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_word(const char *text, int limit) {
    if (text == NULL) {
        return 0;
    }
    int len = (int)strlen(text);
    if (len == 0 || len > limit) {
        return 0;
    }
    for (int i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)text[i];
        if (isalnum(ch) || ch == '_' || ch == '-') {
            continue;
        }
        return 0;
    }
    return 1;
}

static const char *const CLASSES[] = {"interceptor", "bomber", "stealth"};
static const char *const STAT_FIELDS[] = {"atk", "def", "speed"};
static const char *const QUERY_FIELDS[] = {"atk", "def", "speed", "power", "missions", "kills", "damage"};
static const char *const OPS[] = {"lt", "le", "eq", "ge", "gt", "ne"};

int valid_class(const char *text) {
    return parse_choice(text, CLASSES, 3);
}

int valid_stat_field(const char *text) {
    return parse_choice(text, STAT_FIELDS, 3);
}

int valid_query_field(const char *text) {
    return parse_choice(text, QUERY_FIELDS, 7);
}

int valid_op(const char *text) {
    return parse_choice(text, OPS, 6);
}

int compare_values(int left, const char *op, int right) {
    if (strcmp(op, "lt") == 0) {
        return left < right;
    }
    if (strcmp(op, "le") == 0) {
        return left <= right;
    }
    if (strcmp(op, "eq") == 0) {
        return left == right;
    }
    if (strcmp(op, "ge") == 0) {
        return left >= right;
    }
    if (strcmp(op, "gt") == 0) {
        return left > right;
    }
    return left != right;
}
