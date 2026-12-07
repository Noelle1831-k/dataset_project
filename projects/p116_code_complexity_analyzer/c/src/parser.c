#include "app.h"

static const char *ID_CHARS =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
static const char *NAME_CHARS =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-.";

static bool chars_ok(const char *tok, const char *allowed) {
    int pos = 0;
    if (tok[0] == '\0') {
        return false;
    }
    while (tok[pos] != '\0') {
        if (strchr(allowed, tok[pos]) == NULL) {
            return false;
        }
        pos += 1;
    }
    return true;
}

int tokenize_line(char *line, char **tokens, int limit) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' ||
               *cursor == '\n') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count < limit) {
            tokens[count] = cursor;
        }
        count += 1;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\r' && *cursor != '\n') {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool valid_id(const char *tok) {
    size_t len = strlen(tok);
    if (len < 1 || len > ID_MAX) {
        return false;
    }
    return chars_ok(tok, ID_CHARS);
}

bool valid_name(const char *tok) {
    size_t len = strlen(tok);
    if (len < 1 || len > NAME_MAX) {
        return false;
    }
    return chars_ok(tok, NAME_CHARS);
}

int parse_int(const char *tok, int lo, int hi, int *out) {
    size_t len = strlen(tok);
    size_t pos = 0;
    int sign = 1;
    int idx = 0;
    long long value = 0;
    bool digits_ok = true;
    if (len == 0) {
        return PARSE_BAD;
    }
    if (tok[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (tok[0] == '+') {
        pos = 1;
    }
    if (strlen(tok + pos) == 0) {
        return PARSE_BAD;
    }
    while (tok[pos] != '\0') {
        if (tok[pos] < '0' || tok[pos] > '9') {
            digits_ok = false;
        }
        pos += 1;
    }
    if (pos > 10) {
        return digits_ok ? PARSE_RANGE : PARSE_BAD;
    }
    if (!digits_ok) {
        return PARSE_BAD;
    }
    pos = (tok[0] == '-' || tok[0] == '+') ? 1 : 0;
    while (tok[pos] != '\0') {
        value = value * 10 + (long long)(tok[pos] - '0');
        idx += 1;
        pos += 1;
    }
    if (idx > 9) {
        return PARSE_RANGE;
    }
    value = value * sign;
    if (value < (long long)lo || value > (long long)hi) {
        return PARSE_RANGE;
    }
    *out = (int)value;
    return PARSE_OK;
}

bool need_args(int count, int expected) {
    return count == expected;
}

const char *parse_error(int status) {
    if (status == PARSE_BAD) {
        return "BAD_ARGS";
    }
    if (status == PARSE_RANGE) {
        return "RANGE";
    }
    return "OK";
}
