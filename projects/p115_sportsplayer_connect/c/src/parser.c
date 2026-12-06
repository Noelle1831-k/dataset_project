#include "app.h"

static bool space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n'
        || ch == '\v' || ch == '\f';
}

static bool letter_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    return false;
}

static bool digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

int split_tokens(const char *line, char tokens[][TOKEN_MAX]) {
    int count = 0;
    int pos = 0;
    int length = (int)strlen(line);
    while (pos < length) {
        while (pos < length && space_char(line[pos])) {
            pos++;
        }
        if (pos >= length || count >= TOKEN_COUNT) {
            break;
        }
        int used = 0;
        while (pos < length && !space_char(line[pos])) {
            if (used < TOKEN_MAX - 1) {
                tokens[count][used] = line[pos];
                used++;
            }
            pos++;
        }
        tokens[count][used] = '\0';
        count++;
    }
    return count;
}

bool is_blank(const char *line) {
    int pos = 0;
    while (line[pos] != '\0') {
        if (!space_char(line[pos])) {
            return false;
        }
        pos++;
    }
    return true;
}

bool is_comment(const char *line) {
    int pos = 0;
    while (line[pos] != '\0') {
        if (space_char(line[pos])) {
            pos++;
            continue;
        }
        return line[pos] == '#';
    }
    return false;
}

bool parse_int(const char *text, int *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int sign = 1;
    int pos = 0;
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (text[0] == '+') {
        pos = 1;
    }
    if (text[pos] == '\0') {
        return false;
    }
    long long value = 0;
    while (text[pos] != '\0') {
        if (!digit_char(text[pos])) {
            return false;
        }
        value = value * 10 + (text[pos] - '0');
        if (value > INT_CAP) {
            return false;
        }
        pos++;
    }
    *out = (int)(sign * (int)value);
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool valid_id(const char *text) {
    if (text == NULL) {
        return false;
    }
    int length = (int)strlen(text);
    if (length < 1 || length > ID_MAX_LEN) {
        return false;
    }
    for (int i = 0; i < length; i++) {
        char ch = text[i];
        if (ch == '_' || letter_char(ch) || digit_char(ch)) {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_sport(const char *text) {
    if (text == NULL) {
        return false;
    }
    int length = (int)strlen(text);
    if (length < 1 || length > SPORT_MAX_LEN) {
        return false;
    }
    for (int i = 0; i < length; i++) {
        if (!letter_char(text[i])) {
            return false;
        }
    }
    return true;
}

void copy_lower(const char *text, char *out) {
    int pos = 0;
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch - 'A' + 'a');
        }
        out[pos] = ch;
        pos++;
    }
    out[pos] = '\0';
}

void copy_upper(const char *text, char *out) {
    int pos = 0;
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        out[pos] = ch;
        pos++;
    }
    out[pos] = '\0';
}

void normalize_sport(const char *text, char *out) {
    copy_upper(text, out);
}
