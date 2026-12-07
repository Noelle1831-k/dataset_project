#include "app.hpp"

#include <cctype>
#include <string>

using namespace std;

struct CalcError {
    string code;
};

static string trim_copy(const string &text) {
    size_t begin = 0;
    size_t end = text.size();
    while (begin < end && isspace(static_cast<unsigned char>(text[begin]))) {
        begin += 1;
    }
    while (end > begin && isspace(static_cast<unsigned char>(text[end - 1]))) {
        end -= 1;
    }
    return text.substr(begin, end - begin);
}

static string upper_copy(const string &text) {
    string result = text;
    for (size_t i = 0; i < result.size(); i += 1) {
        result[i] = static_cast<char>(toupper(static_cast<unsigned char>(result[i])));
    }
    return result;
}

long long checked(long long value) {
    if (value > LIMIT || value < -LIMIT) {
        throw CalcError{"OVERFLOW"};
    }
    return value;
}

long long trunc_div(long long a, long long b) {
    if (b == 0) {
        throw CalcError{"DIV_ZERO"};
    }
    long long numerator = a < 0 ? -a : a;
    long long denominator = b < 0 ? -b : b;
    long long quotient = numerator / denominator;
    if ((a < 0) != (b < 0)) {
        quotient = -quotient;
    }
    return quotient;
}

long long trunc_mod(long long a, long long b) {
    if (b == 0) {
        throw CalcError{"DIV_ZERO"};
    }
    long long remainder = (a < 0 ? -a : a) % (b < 0 ? -b : b);
    return a < 0 ? -remainder : remainder;
}

long long safe_add(long long a, long long b) {
    return checked(a + b);
}

long long safe_sub(long long a, long long b) {
    return checked(a - b);
}

long long safe_mul(long long a, long long b) {
    if (a == 0 || b == 0) {
        return 0;
    }
    long long left = a < 0 ? -a : a;
    long long right = b < 0 ? -b : b;
    if (left > LIMIT / right) {
        throw CalcError{"OVERFLOW"};
    }
    return a * b;
}

long long safe_pow(long long base, long long exponent) {
    if (exponent < 0) {
        throw CalcError{"DOMAIN"};
    }
    if (exponent == 0) {
        return 1;
    }
    if (base == 0) {
        return 0;
    }
    if (base == 1) {
        return 1;
    }
    if (base == -1) {
        return exponent % 2 == 0 ? 1 : -1;
    }
    if (exponent > 30) {
        throw CalcError{"OVERFLOW"};
    }
    long long result = 1;
    for (long long i = 0; i < exponent; i += 1) {
        result = safe_mul(result, base);
    }
    return result;
}

long long sin_milli(long long degrees) {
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

static long long tan_milli(long long degrees) {
    long long sine = sin_milli(degrees);
    long long cosine = cos_milli(degrees);
    if (cosine == 0) {
        throw CalcError{"DOMAIN"};
    }
    return trunc_div(sine * 1000, cosine);
}

static long long log2_milli(long long value) {
    if (value < 1) {
        throw CalcError{"DOMAIN"};
    }
    long long result = 0;
    while (value > 1) {
        value /= 2;
        result += 1;
    }
    return result;
}

static long long exp_milli(long long value) {
    if (value < 0 || value > 20) {
        throw CalcError{"DOMAIN"};
    }
    long long result = 1000;
    for (long long i = 0; i < value; i += 1) {
        result = result * 2718 / 1000;
    }
    return result;
}

class ExprParser {
public:
    ExprParser(const string &text, const Store &store) : text(text), pos(0), store(store) {}

    long long parse() {
        long long value = parse_expr();
        skip();
        if (pos != text.size()) {
            throw CalcError{"BAD_EXPR"};
        }
        return value;
    }

private:
    const string &text;
    size_t pos;
    const Store &store;

    void skip() {
        while (pos < text.size() && isspace(static_cast<unsigned char>(text[pos]))) {
            pos += 1;
        }
    }

    char peek() {
        skip();
        return pos < text.size() ? text[pos] : '\0';
    }

    long long parse_expr() {
        long long value = parse_term();
        while (true) {
            char ch = peek();
            if (ch == '+') {
                pos += 1;
                value = safe_add(value, parse_term());
            } else if (ch == '-') {
                pos += 1;
                value = safe_sub(value, parse_term());
            } else {
                return value;
            }
        }
    }

    long long parse_term() {
        long long value = parse_unary();
        while (true) {
            char ch = peek();
            if (ch == '*') {
                pos += 1;
                value = safe_mul(value, parse_unary());
            } else if (ch == '/') {
                pos += 1;
                value = trunc_div(value, parse_unary());
            } else if (ch == '%') {
                pos += 1;
                value = trunc_mod(value, parse_unary());
            } else {
                return value;
            }
        }
    }

    long long parse_unary() {
        char ch = peek();
        if (ch == '-') {
            pos += 1;
            return checked(-parse_unary());
        }
        if (ch == '+') {
            pos += 1;
            return parse_unary();
        }
        return parse_power();
    }

    long long parse_power() {
        long long base = parse_primary();
        if (peek() == '^') {
            pos += 1;
            return safe_pow(base, parse_unary());
        }
        return base;
    }

    long long parse_primary() {
        char ch = peek();
        if (ch == '(') {
            pos += 1;
            long long value = parse_expr();
            if (peek() != ')') {
                throw CalcError{"BAD_EXPR"};
            }
            pos += 1;
            return value;
        }
        if (isdigit(static_cast<unsigned char>(ch))) {
            long long value = 0;
            while (pos < text.size() && isdigit(static_cast<unsigned char>(text[pos]))) {
                value = value * 10 + (text[pos] - '0');
                if (value > LIMIT) {
                    throw CalcError{"OVERFLOW"};
                }
                pos += 1;
            }
            return value;
        }
        if (isalpha(static_cast<unsigned char>(ch)) || ch == '_') {
            size_t start = pos;
            while (pos < text.size()) {
                char current = text[pos];
                if (!isalnum(static_cast<unsigned char>(current)) && current != '_') {
                    break;
                }
                pos += 1;
            }
            string name = text.substr(start, pos - start);
            if (peek() == '(') {
                return parse_call(name);
            }
            long long value = 0;
            if (!store.get(name, value)) {
                throw CalcError{"UNKNOWN"};
            }
            return value;
        }
        throw CalcError{"BAD_EXPR"};
    }

    long long parse_call(const string &name) {
        pos += 1;
        long long argument = parse_expr();
        if (peek() != ')') {
            throw CalcError{"BAD_EXPR"};
        }
        pos += 1;
        string func = upper_copy(name);
        if (func == "ABS") {
            return argument < 0 ? -argument : argument;
        }
        if (func == "SQRT") {
            if (argument < 0) {
                throw CalcError{"DOMAIN"};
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
            return high;
        }
        if (func == "SIN") {
            return sin_milli(argument);
        }
        if (func == "COS") {
            return cos_milli(argument);
        }
        if (func == "TAN") {
            return tan_milli(argument);
        }
        if (func == "LOG") {
            return log2_milli(argument);
        }
        if (func == "EXP") {
            return exp_milli(argument);
        }
        throw CalcError{"BAD_EXPR"};
    }
};

bool evaluate_expression(const string &text, const Store &store, long long &out, string &error) {
    try {
        out = ExprParser(text, store).parse();
        error.clear();
        return true;
    } catch (const CalcError &failure) {
        error = failure.code;
        return false;
    }
}

void split_command(const string &line, string &command, string &rest) {
    string text = trim_copy(line);
    if (text.empty()) {
        command.clear();
        rest.clear();
        return;
    }
    size_t index = 0;
    while (index < text.size() && !isspace(static_cast<unsigned char>(text[index]))) {
        index += 1;
    }
    command = upper_copy(text.substr(0, index));
    rest = trim_copy(text.substr(index));
}

bool split_first(const string &text, string &token, string &rest) {
    string trimmed = trim_copy(text);
    if (trimmed.empty()) {
        token.clear();
        rest.clear();
        return false;
    }
    size_t index = 0;
    while (index < trimmed.size() && !isspace(static_cast<unsigned char>(trimmed[index]))) {
        index += 1;
    }
    token = trimmed.substr(0, index);
    rest = trim_copy(trimmed.substr(index));
    return true;
}

bool valid_name(const string &name) {
    if (name.empty() || static_cast<int>(name.size()) > MAX_NAME) {
        return false;
    }
    if (!isalpha(static_cast<unsigned char>(name[0])) && name[0] != '_') {
        return false;
    }
    for (size_t i = 1; i < name.size(); i += 1) {
        char ch = name[i];
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            return false;
        }
    }
    return true;
}

int parse_count(const string &text) {
    string token;
    string rest;
    if (!split_first(text, token, rest) || !rest.empty()) {
        return -1;
    }
    if (token.empty()) {
        return -1;
    }
    long long value = 0;
    for (size_t i = 0; i < token.size(); i += 1) {
        if (!isdigit(static_cast<unsigned char>(token[i]))) {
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
    return static_cast<int>(value);
}
