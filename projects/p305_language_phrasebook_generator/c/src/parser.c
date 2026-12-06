#include "app.h"

const char *const CATEGORIES[CAT_COUNT] = {"greeting", "dining", "transport",
                                           "shopping", "emergency", "custom"};
const char *const GOALS[GOAL_COUNT] = {"travel", "fluency", "business", "exam"};
const char *const FIELDS[FIELD_COUNT] = {"cat", "level", "mastery", "text"};

bool is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

bool is_alpha_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    return ch >= 'A' && ch <= 'Z';
}

bool is_ident(const char *tok) {
    int len = (int)strlen(tok);
    if (len < 1 || len > MAX_IDENT) {
        return false;
    }
    if (!is_alpha_char(tok[0]) && !is_digit_char(tok[0])) {
        return false;
    }
    int i = 1;
    while (i < len) {
        char ch = tok[i];
        if (is_alpha_char(ch) || is_digit_char(ch) || ch == '_' || ch == '-') {
            i += 1;
            continue;
        }
        return false;
    }
    return true;
}

bool is_text_token(const char *tok) {
    int len = (int)strlen(tok);
    if (len < 1 || len > MAX_TEXT) {
        return false;
    }
    int i = 0;
    while (i < len) {
        char ch = tok[i];
        if (!is_alpha_char(ch) && !is_digit_char(ch) && ch != '_') {
            return false;
        }
        i += 1;
    }
    return true;
}

bool parse_int_token(const char *tok, int *value) {
    int len = (int)strlen(tok);
    if (len < 1) {
        return false;
    }
    int start = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        start = 1;
    }
    if (start == len) {
        return false;
    }
    long long acc = 0;
    int cursor = start;
    while (cursor < len) {
        if (!is_digit_char(tok[cursor])) {
            return false;
        }
        acc = acc * 10 + (long long)(tok[cursor] - '0');
        if (acc > 2147483648LL) {
            return false;
        }
        cursor += 1;
    }
    if (tok[0] == '-') {
        acc = -acc;
    }
    if (acc < -2147483648LL || acc > 2147483647LL) {
        return false;
    }
    *value = (int)acc;
    return true;
}

bool parse_level(const char *tok, int *value) {
    int parsed = 0;
    if (!parse_int_token(tok, &parsed)) {
        return false;
    }
    if (parsed < 1 || parsed > 5) {
        return false;
    }
    *value = parsed;
    return true;
}

bool parse_mastery(const char *tok, int *value) {
    int parsed = 0;
    if (!parse_int_token(tok, &parsed)) {
        return false;
    }
    if (parsed < 0 || parsed > 100) {
        return false;
    }
    *value = parsed;
    return true;
}

int category_index(const char *tok) {
    int i = 0;
    while (i < CAT_COUNT) {
        if (strcmp(tok, CATEGORIES[i]) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int goal_index(const char *tok) {
    int i = 0;
    while (i < GOAL_COUNT) {
        if (strcmp(tok, GOALS[i]) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int field_index(const char *tok) {
    int i = 0;
    while (i < FIELD_COUNT) {
        if (strcmp(tok, FIELDS[i]) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int tokenize(const char *line, char (*out)[TOKEN_MAX], int max_tokens) {
    int count = 0;
    int cursor = 0;
    int len = (int)strlen(line);
    while (cursor < len) {
        while (cursor < len && (line[cursor] == ' ' || line[cursor] == '\t' ||
                                line[cursor] == '\r' || line[cursor] == '\n' ||
                                line[cursor] == '\v' || line[cursor] == '\f')) {
            cursor += 1;
        }
        if (cursor >= len) {
            break;
        }
        int cell = 0;
        while (cursor < len && line[cursor] != ' ' && line[cursor] != '\t' &&
               line[cursor] != '\r' && line[cursor] != '\n' && line[cursor] != '\v' &&
               line[cursor] != '\f') {
            if (count < max_tokens && cell < TOKEN_MAX - 1) {
                out[count][cell] = line[cursor];
                cell += 1;
            }
            cursor += 1;
        }
        if (count < max_tokens) {
            out[count][cell] = '\0';
            count += 1;
        }
    }
    return count;
}
