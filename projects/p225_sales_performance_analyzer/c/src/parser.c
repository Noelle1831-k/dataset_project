#include "app.h"

jmp_buf g_error_env;
char g_error_code[16];

_Noreturn void fail(const char *code) {
    size_t n = strlen(code);
    if (n >= sizeof(g_error_code)) {
        n = sizeof(g_error_code) - 1;
    }
    memcpy(g_error_code, code, n);
    g_error_code[n] = '\0';
    longjmp(g_error_env, 1);
}

static bool space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n') {
        return true;
    }
    return ch == '\r' || ch == '\v' || ch == '\f';
}

int split_tokens(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p != '\0' && space_char(*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = p;
        count += 1;
        while (*p != '\0' && !space_char(*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        *p = '\0';
        p += 1;
    }
    return count;
}

int parse_int(const char *token, int lo, int hi) {
    if (token == NULL || token[0] == '\0') {
        fail("ARG");
    }
    size_t i = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        i = 1;
    }
    if (token[i] == '\0') {
        fail("ARG");
    }
    long long value = 0;
    while (token[i] != '\0') {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            fail("ARG");
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > 1000000000000LL) {
            fail("RANGE");
        }
        i += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < (long long)lo || value > (long long)hi) {
        fail("RANGE");
    }
    return (int)value;
}

bool valid_word(const char *token, size_t max_len) {
    if (token == NULL) {
        return false;
    }
    size_t n = strlen(token);
    if (n < WORD_MIN || n > max_len) {
        return false;
    }
    for (size_t i = 0; i < n; i += 1) {
        char ch = token[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

const char *parse_name(const char *token) {
    if (!valid_word(token, WORD_MAX)) {
        fail("ARG");
    }
    return token;
}

const char *parse_region(const char *token) {
    if (!valid_word(token, REGION_MAX)) {
        fail("ARG");
    }
    return token;
}

int parse_id(const char *token) {
    return parse_int(token, ID_MIN, ID_MAX);
}

int parse_amount(const char *token) {
    return parse_int(token, AMOUNT_MIN, AMOUNT_MAX);
}

int parse_units(const char *token) {
    return parse_int(token, UNITS_MIN, UNITS_MAX);
}

int parse_limit(const char *token) {
    return parse_int(token, LIMIT_MIN, LIMIT_MAX);
}

void need_argc(int argc, int expected) {
    if (argc != expected) {
        fail("SYNTAX");
    }
}

void need_range(int argc, int low, int high) {
    if (argc < low || argc > high) {
        fail("SYNTAX");
    }
}
