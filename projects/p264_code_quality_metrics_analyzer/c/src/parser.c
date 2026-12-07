#include "app.h"

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

void split_fields(const char *line, Tokens *out) {
    out->count = 0;
    int used = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        if (is_space_char(line[index])) {
            if (used > 0) {
                out->tok[out->count][used] = '\0';
                out->count += 1;
                used = 0;
            }
        } else if (out->count < MAX_TOKENS) {
            if (used < MAX_TOKEN - 1) {
                out->tok[out->count][used] = line[index];
                used += 1;
            }
        }
        index += 1;
    }
    if (used > 0 && out->count < MAX_TOKENS) {
        out->tok[out->count][used] = '\0';
        out->count += 1;
    }
}

bool is_blank(const char *line) {
    size_t index = 0;
    while (line[index] != '\0') {
        if (!is_space_char(line[index])) {
            return false;
        }
        index += 1;
    }
    return true;
}

void upper_copy(const char *source, char *dest) {
    size_t index = 0;
    while (source[index] != '\0') {
        char ch = source[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        dest[index] = ch;
        index += 1;
    }
    dest[index] = '\0';
}

bool parse_int_token(const char *token, int *out) {
    size_t length = strlen(token);
    if (length == 0) {
        return false;
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start >= length || length - start > 9) {
        return false;
    }
    long long value = 0;
    size_t index = start;
    while (index < length) {
        if (token[index] < '0' || token[index] > '9') {
            return false;
        }
        value = value * 10 + (token[index] - '0');
        index += 1;
    }
    if (token[0] == '-') {
        value = -value;
    }
    *out = (int)value;
    return true;
}

bool parse_bounded(const char *token, int low, int high, int *out) {
    int value = 0;
    if (!parse_int_token(token, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool valid_token(const char *token, size_t max_len) {
    size_t length = strlen(token);
    if (length == 0 || length > max_len) {
        return false;
    }
    size_t index = 0;
    while (index < length) {
        char ch = token[index];
        bool digit = ch >= '0' && ch <= '9';
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool mark = ch == '_' || ch == '-';
        if (!digit && !lower && !upper && !mark) {
            return false;
        }
        index += 1;
    }
    return true;
}

bool valid_ident(const char *token) {
    return valid_token(token, MAX_ID_LEN);
}

const char *normalize_field(const char *token) {
    if (strcmp(token, "loc") == 0 || strcmp(token, "lines") == 0) {
        return "loc";
    }
    if (strcmp(token, "cx") == 0 || strcmp(token, "complexity") == 0) {
        return "cx";
    }
    if (strcmp(token, "dup") == 0 || strcmp(token, "duplication") == 0) {
        return "dup";
    }
    if (strcmp(token, "cov") == 0 || strcmp(token, "coverage") == 0) {
        return "cov";
    }
    if (strcmp(token, "style") == 0 || strcmp(token, "violations") == 0) {
        return "style";
    }
    return NULL;
}

bool field_value(const char *field, const char *token, int *out) {
    if (strcmp(field, "loc") == 0) {
        return parse_bounded(token, 1, 100000, out);
    }
    if (strcmp(field, "cx") == 0) {
        return parse_bounded(token, 1, 1000, out);
    }
    if (strcmp(field, "dup") == 0) {
        return parse_bounded(token, 0, 10000, out);
    }
    if (strcmp(field, "cov") == 0) {
        return parse_bounded(token, 0, 10000, out);
    }
    if (strcmp(field, "style") == 0) {
        return parse_bounded(token, 0, 1000, out);
    }
    return false;
}

bool numeric_field(const char *field) {
    return strcmp(field, "loc") == 0 || strcmp(field, "cx") == 0 ||
           strcmp(field, "dup") == 0 || strcmp(field, "cov") == 0 ||
           strcmp(field, "style") == 0 || strcmp(field, "score") == 0;
}
