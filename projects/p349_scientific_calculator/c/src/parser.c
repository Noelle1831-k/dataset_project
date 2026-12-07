#include "app.h"
#include <ctype.h>

typedef struct {
    const char *text;
    int pos;
    const Store *store;
    char *error;
    size_t error_cap;
    int failed;
} Expr;

static void fail(Expr *p, const char *code) {
    if (!p->failed) {
        p->failed = 1;
        snprintf(p->error, p->error_cap, "%s", code);
    }
}

static int checked(Expr *p, long long value, long long *out) {
    if (value > LIMIT || value < -LIMIT) {
        fail(p, "OVERFLOW");
        return 0;
    }
    *out = value;
    return 1;
}

long long trunc_div(long long a, long long b) {
    long long q = llabs(a) / llabs(b);
    if ((a < 0) != (b < 0)) {
        q = -q;
    }
    return q;
}

static long long trunc_mod(long long a, long long b) {
    long long r = llabs(a) % llabs(b);
    if (a < 0) {
        r = -r;
    }
    return r;
}

static int safe_add(Expr *p, long long a, long long b, long long *out) {
    return checked(p, a + b, out);
}

static int safe_sub(Expr *p, long long a, long long b, long long *out) {
    return checked(p, a - b, out);
}

static int safe_mul(Expr *p, long long a, long long b, long long *out) {
    if (a == 0 || b == 0) {
        *out = 0;
        return 1;
    }
    if (llabs(a) > LIMIT / llabs(b)) {
        fail(p, "OVERFLOW");
        return 0;
    }
    *out = a * b;
    return 1;
}

static int safe_pow(Expr *p, long long base, long long exponent, long long *out) {
    if (exponent < 0) {
        fail(p, "DOMAIN");
        return 0;
    }
    if (exponent == 0) {
        *out = 1;
        return 1;
    }
    if (base == 0) {
        *out = 0;
        return 1;
    }
    if (base == 1) {
        *out = 1;
        return 1;
    }
    if (base == -1) {
        *out = (exponent % 2 == 0) ? 1 : -1;
        return 1;
    }
    if (exponent > 30) {
        fail(p, "OVERFLOW");
        return 0;
    }
    long long result = 1;
    for (long long i = 0; i < exponent; i += 1) {
        if (!safe_mul(p, result, base, &result)) {
            return 0;
        }
    }
    *out = result;
    return 1;
}

static long long sin_milli(long long degrees) {
    long long angle = degrees % 360;
    if (angle < 0) {
        angle += 360;
    }
    long long sign = 1;
    if (angle > 180) {
        angle -= 180;
        sign = -1;
    }
    long long product = angle * (180 - angle);
    return sign * ((4000 * product) / (40500 - product));
}

static long long cos_milli(long long degrees) {
    return sin_milli(degrees + 90);
}

static int tan_milli(Expr *p, long long degrees, long long *out) {
    long long sine = sin_milli(degrees);
    long long cosine = cos_milli(degrees);
    if (cosine == 0) {
        fail(p, "DOMAIN");
        return 0;
    }
    *out = trunc_div(sine * 1000, cosine);
    return 1;
}

static int log2_milli(Expr *p, long long value, long long *out) {
    if (value < 1) {
        fail(p, "DOMAIN");
        return 0;
    }
    long long result = 0;
    while (value > 1) {
        value /= 2;
        result += 1;
    }
    *out = result;
    return 1;
}

static int exp_milli(Expr *p, long long value, long long *out) {
    if (value < 0 || value > 20) {
        fail(p, "DOMAIN");
        return 0;
    }
    long long result = 1000;
    for (long long i = 0; i < value; i += 1) {
        result = result * 2718 / 1000;
    }
    *out = result;
    return 1;
}

static void skip_space(Expr *p) {
    while (p->text[p->pos] != '\0' && isspace((unsigned char)p->text[p->pos])) {
        p->pos += 1;
    }
}

static char peek_char(Expr *p) {
    skip_space(p);
    return p->text[p->pos];
}

static int parse_expr(Expr *p, long long *out);
static int parse_unary(Expr *p, long long *out);

static int parse_call(Expr *p, const char *name, long long *out) {
    p->pos += 1;
    long long argument = 0;
    if (!parse_expr(p, &argument)) {
        return 0;
    }
    if (peek_char(p) != ')') {
        fail(p, "BAD_EXPR");
        return 0;
    }
    p->pos += 1;
    char upper[MAX_NAME + 1];
    size_t length = strlen(name);
    if (length > MAX_NAME) {
        length = MAX_NAME;
    }
    for (size_t i = 0; i < length; i += 1) {
        upper[i] = (char)toupper((unsigned char)name[i]);
    }
    upper[length] = '\0';
    if (strcmp(upper, "ABS") == 0) {
        *out = llabs(argument);
        return 1;
    }
    if (strcmp(upper, "SQRT") == 0) {
        if (argument < 0) {
            fail(p, "DOMAIN");
            return 0;
        }
        long long low = 0;
        long long high = 31623;
        while (low <= high) {
            long long mid = (low + high) / 2;
            if (mid * mid <= argument) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        *out = high;
        return 1;
    }
    if (strcmp(upper, "SIN") == 0) {
        *out = sin_milli(argument);
        return 1;
    }
    if (strcmp(upper, "COS") == 0) {
        *out = cos_milli(argument);
        return 1;
    }
    if (strcmp(upper, "TAN") == 0) {
        return tan_milli(p, argument, out);
    }
    if (strcmp(upper, "LOG") == 0) {
        return log2_milli(p, argument, out);
    }
    if (strcmp(upper, "EXP") == 0) {
        return exp_milli(p, argument, out);
    }
    fail(p, "BAD_EXPR");
    return 0;
}

static int parse_primary(Expr *p, long long *out) {
    char ch = peek_char(p);
    if (ch == '(') {
        p->pos += 1;
        long long value = 0;
        if (!parse_expr(p, &value)) {
            return 0;
        }
        if (peek_char(p) != ')') {
            fail(p, "BAD_EXPR");
            return 0;
        }
        p->pos += 1;
        *out = value;
        return 1;
    }
    if (isdigit((unsigned char)ch)) {
        long long value = 0;
        while (isdigit((unsigned char)p->text[p->pos])) {
            int digit = p->text[p->pos] - '0';
            if (value > (LIMIT - digit) / 10) {
                fail(p, "OVERFLOW");
                return 0;
            }
            value = value * 10 + digit;
            p->pos += 1;
        }
        *out = value;
        return 1;
    }
    if (isalpha((unsigned char)ch) || ch == '_') {
        int start = p->pos;
        while (p->text[p->pos] != '\0') {
            char next = p->text[p->pos];
            if (!isalnum((unsigned char)next) && next != '_') {
                break;
            }
            p->pos += 1;
        }
        char name[MAX_NAME + 1];
        int length = p->pos - start;
        if (length > MAX_NAME) {
            length = MAX_NAME;
        }
        for (int i = 0; i < length; i += 1) {
            name[i] = p->text[start + i];
        }
        name[length] = '\0';
        if (peek_char(p) == '(') {
            return parse_call(p, name, out);
        }
        if (!store_get(p->store, name, out)) {
            fail(p, "UNKNOWN");
            return 0;
        }
        return 1;
    }
    fail(p, "BAD_EXPR");
    return 0;
}

static int parse_power(Expr *p, long long *out) {
    long long base = 0;
    if (!parse_primary(p, &base)) {
        return 0;
    }
    if (peek_char(p) == '^') {
        p->pos += 1;
        long long exponent = 0;
        if (!parse_unary(p, &exponent)) {
            return 0;
        }
        return safe_pow(p, base, exponent, out);
    }
    *out = base;
    return 1;
}

static int parse_unary(Expr *p, long long *out) {
    char ch = peek_char(p);
    if (ch == '-') {
        p->pos += 1;
        long long value = 0;
        if (!parse_unary(p, &value)) {
            return 0;
        }
        return checked(p, -value, out);
    }
    if (ch == '+') {
        p->pos += 1;
        return parse_unary(p, out);
    }
    return parse_power(p, out);
}

static int parse_term(Expr *p, long long *out) {
    long long value = 0;
    if (!parse_unary(p, &value)) {
        return 0;
    }
    while (1) {
        char ch = peek_char(p);
        if (ch == '*') {
            p->pos += 1;
            long long next = 0;
            if (!parse_unary(p, &next)) {
                return 0;
            }
            if (!safe_mul(p, value, next, &value)) {
                return 0;
            }
        } else if (ch == '/') {
            p->pos += 1;
            long long next = 0;
            if (!parse_unary(p, &next)) {
                return 0;
            }
            if (next == 0) {
                fail(p, "DIV_ZERO");
                return 0;
            }
            value = trunc_div(value, next);
        } else if (ch == '%') {
            p->pos += 1;
            long long next = 0;
            if (!parse_unary(p, &next)) {
                return 0;
            }
            if (next == 0) {
                fail(p, "DIV_ZERO");
                return 0;
            }
            value = trunc_mod(value, next);
        } else {
            *out = value;
            return 1;
        }
    }
}

static int parse_expr(Expr *p, long long *out) {
    long long value = 0;
    if (!parse_term(p, &value)) {
        return 0;
    }
    while (1) {
        char ch = peek_char(p);
        if (ch == '+') {
            p->pos += 1;
            long long next = 0;
            if (!parse_term(p, &next)) {
                return 0;
            }
            if (!safe_add(p, value, next, &value)) {
                return 0;
            }
        } else if (ch == '-') {
            p->pos += 1;
            long long next = 0;
            if (!parse_term(p, &next)) {
                return 0;
            }
            if (!safe_sub(p, value, next, &value)) {
                return 0;
            }
        } else {
            *out = value;
            return 1;
        }
    }
}

int evaluate_expression(const char *text, const Store *store, long long *out, char *error, size_t error_cap) {
    Expr parser;
    parser.text = text;
    parser.pos = 0;
    parser.store = store;
    parser.error = error;
    parser.error_cap = error_cap;
    parser.failed = 0;
    error[0] = '\0';
    long long value = 0;
    if (!parse_expr(&parser, &value)) {
        if (error[0] == '\0') {
            snprintf(error, error_cap, "%s", "BAD_EXPR");
        }
        return 0;
    }
    skip_space(&parser);
    if (parser.text[parser.pos] != '\0') {
        snprintf(error, error_cap, "%s", "BAD_EXPR");
        return 0;
    }
    *out = value;
    return 1;
}

void split_command(const char *line, char *command, size_t command_cap, char *rest, size_t rest_cap) {
    size_t index = 0;
    while (line[index] != '\0' && isspace((unsigned char)line[index])) {
        index += 1;
    }
    size_t start = index;
    while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
        index += 1;
    }
    size_t length = index - start;
    if (length >= command_cap) {
        length = command_cap - 1;
    }
    for (size_t i = 0; i < length; i += 1) {
        command[i] = (char)toupper((unsigned char)line[start + i]);
    }
    command[length] = '\0';
    while (line[index] != '\0' && isspace((unsigned char)line[index])) {
        index += 1;
    }
    snprintf(rest, rest_cap, "%s", line + index);
}

int split_first(const char *text, char *token, size_t token_cap, char *rest, size_t rest_cap) {
    size_t index = 0;
    while (text[index] != '\0' && isspace((unsigned char)text[index])) {
        index += 1;
    }
    size_t start = index;
    while (text[index] != '\0' && !isspace((unsigned char)text[index])) {
        index += 1;
    }
    size_t length = index - start;
    if (length >= token_cap) {
        length = token_cap - 1;
    }
    for (size_t i = 0; i < length; i += 1) {
        token[i] = text[start + i];
    }
    token[length] = '\0';
    while (text[index] != '\0' && isspace((unsigned char)text[index])) {
        index += 1;
    }
    snprintf(rest, rest_cap, "%s", text + index);
    return length > 0;
}

int valid_name(const char *name) {
    size_t length = strlen(name);
    if (length == 0 || length > MAX_NAME) {
        return 0;
    }
    if (!isalpha((unsigned char)name[0]) && name[0] != '_') {
        return 0;
    }
    for (size_t i = 1; i < length; i += 1) {
        if (!isalnum((unsigned char)name[i]) && name[i] != '_') {
            return 0;
        }
    }
    return 1;
}

int parse_count(const char *text) {
    char token[MAX_NAME + 1];
    char rest[MAX_NAME + 1];
    split_first(text, token, sizeof(token), rest, sizeof(rest));
    if (rest[0] != '\0') {
        return -1;
    }
    if (token[0] == '\0') {
        return -1;
    }
    long long value = 0;
    for (size_t i = 0; token[i] != '\0'; i += 1) {
        if (!isdigit((unsigned char)token[i])) {
            return -1;
        }
        value = value * 10 + (token[i] - '0');
        if (value > MAX_VARS) {
            return -1;
        }
    }
    if (value < 1) {
        return -1;
    }
    return (int)value;
}
