#include "app.h"
#include <stdarg.h>

static const char *const SPORT_NAMES[SPORT_COUNT] = {"run", "swim", "jump", "lift"};

int tokenize_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    size_t i = 0;
    size_t len = strlen(line);
    while (i < len) {
        while (i < len && (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' ||
                           line[i] == '\n' || line[i] == '\v' || line[i] == '\f')) {
            i += 1;
        }
        if (i >= len) {
            break;
        }
        size_t start = i;
        while (i < len && !(line[i] == ' ' || line[i] == '\t' || line[i] == '\r' ||
                            line[i] == '\n' || line[i] == '\v' || line[i] == '\f')) {
            i += 1;
        }
        if (count >= max_tokens) {
            break;
        }
        size_t span = i - start;
        if (span >= TOKEN_LEN) {
            span = TOKEN_LEN - 1;
        }
        memcpy(tokens[count], line + start, span);
        tokens[count][span] = '\0';
        count += 1;
    }
    return count;
}

bool parse_integer(const char *tok, int *out) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    size_t start = 0;
    int sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        start = 1;
    }
    if (tok[start] == '\0') {
        return false;
    }
    long long value = 0;
    size_t i = start;
    while (tok[i] != '\0') {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
        value = value * 10 + (tok[i] - '0');
        if (value > 1000000000LL) {
            return false;
        }
        i += 1;
    }
    *out = (int)(sign * (int)value);
    return true;
}

ParseResult parse_id(const char *tok) {
    ParseResult result = {"SYNTAX", 0};
    int value = 0;
    if (!parse_integer(tok, &value)) {
        return result;
    }
    if (value < 1 || value > MAX_ID) {
        result.code[0] = '\0';
        strncpy(result.code, "ID_RANGE", sizeof(result.code) - 1);
        result.code[sizeof(result.code) - 1] = '\0';
        return result;
    }
    result.code[0] = '\0';
    result.value = value;
    return result;
}

ParseResult parse_score(const char *tok) {
    ParseResult result = {"SYNTAX", 0};
    int value = 0;
    if (!parse_integer(tok, &value)) {
        return result;
    }
    if (value < 0 || value > MAX_SCORE) {
        result.code[0] = '\0';
        strncpy(result.code, "RANGE", sizeof(result.code) - 1);
        result.code[sizeof(result.code) - 1] = '\0';
        return result;
    }
    result.code[0] = '\0';
    result.value = value;
    return result;
}

ParseResult parse_frames(const char *tok) {
    ParseResult result = {"SYNTAX", 0};
    int value = 0;
    if (!parse_integer(tok, &value)) {
        return result;
    }
    if (value < 0 || value > MAX_FRAMES) {
        result.code[0] = '\0';
        strncpy(result.code, "RANGE", sizeof(result.code) - 1);
        result.code[sizeof(result.code) - 1] = '\0';
        return result;
    }
    result.code[0] = '\0';
    result.value = value;
    return result;
}

ParseResult parse_sport(const char *tok) {
    ParseResult result = {"SPORT", -1};
    int i;
    for (i = 0; i < SPORT_COUNT; i += 1) {
        if (strcmp(tok, SPORT_NAMES[i]) == 0) {
            result.code[0] = '\0';
            result.value = i;
            return result;
        }
    }
    return result;
}

ParseResult parse_budget(const char *tok) {
    ParseResult result = {"SYNTAX", 0};
    int value = 0;
    if (!parse_integer(tok, &value)) {
        return result;
    }
    if (value < 0 || value > MAX_BUDGET) {
        result.code[0] = '\0';
        strncpy(result.code, "RANGE", sizeof(result.code) - 1);
        result.code[sizeof(result.code) - 1] = '\0';
        return result;
    }
    result.code[0] = '\0';
    result.value = value;
    return result;
}

const char *sport_at(int index) {
    if (index < 0 || index >= SPORT_COUNT) {
        return "";
    }
    return SPORT_NAMES[index];
}

bool valid_athlete(const char *tok) {
    if (tok == NULL) {
        return false;
    }
    size_t len = strlen(tok);
    if (len == 0 || len > 32) {
        return false;
    }
    size_t i;
    for (i = 0; i < len; i += 1) {
        char ch = tok[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (digit || upper || lower || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

void buf_reset(char *buf, size_t cap) {
    if (cap == 0) {
        return;
    }
    buf[0] = '\0';
}

void buf_add(char *buf, size_t cap, const char *fmt, ...) {
    size_t used = strlen(buf);
    if (used + 2 >= cap) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    int written = vsnprintf(buf + used, cap - used - 1, fmt, args);
    va_end(args);
    if (written < 0) {
        return;
    }
    size_t len = (size_t)written;
    if (used + len + 2 > cap) {
        len = cap - used - 2;
    }
    buf[used + len] = '\n';
    buf[used + len + 1] = '\0';
}
