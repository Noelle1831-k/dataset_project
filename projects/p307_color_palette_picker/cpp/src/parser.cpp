#include "app.hpp"

static const char *ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";

static int digit_value(char ch)
{
    if (ch >= '0' && ch <= '9') {
        return ch - '0';
    }
    if (ch >= 'a' && ch <= 'f') {
        return ch - 'a' + 10;
    }
    if (ch >= 'A' && ch <= 'F') {
        return ch - 'A' + 10;
    }
    return -1;
}

std::vector<std::string> tokenize(const std::string &line)
{
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
            continue;
        }
        current.push_back(ch);
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

bool is_identifier(const std::string &token)
{
    if (token.empty() || token.size() > 16) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); i += 1) {
        if (std::strchr(ID_CHARS, token[i]) == NULL) {
            return false;
        }
    }
    return true;
}

bool parse_int(const std::string &token, int low, int high, int &value)
{
    if (token.empty()) {
        return false;
    }
    std::size_t start = 0;
    int sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start >= token.size()) {
        return false;
    }
    long long acc = 0;
    for (std::size_t i = start; i < token.size(); i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > 2147483647LL) {
            return false;
        }
    }
    long long signed_value = acc * sign;
    if (signed_value < low || signed_value > high) {
        return false;
    }
    value = static_cast<int>(signed_value);
    return true;
}

bool parse_hex(const std::string &token, Color &color)
{
    std::string body = token;
    if (!body.empty() && body[0] == '#') {
        body = body.substr(1);
    }
    if (body.size() != 6) {
        return false;
    }
    for (std::size_t i = 0; i < body.size(); i += 1) {
        if (digit_value(body[i]) < 0) {
            return false;
        }
    }
    color.r = digit_value(body[0]) * 16 + digit_value(body[1]);
    color.g = digit_value(body[2]) * 16 + digit_value(body[3]);
    color.b = digit_value(body[4]) * 16 + digit_value(body[5]);
    return true;
}

std::string format_hex(const Color &color)
{
    auto clamp_channel = [](int value) {
        if (value < 0) {
            return 0;
        }
        if (value > 255) {
            return 255;
        }
        return value;
    };
    char buffer[16];
    std::snprintf(buffer, sizeof(buffer), "#%02x%02x%02x", clamp_channel(color.r),
                  clamp_channel(color.g), clamp_channel(color.b));
    return std::string(buffer);
}

int trunc_div(int num, int den)
{
    if (den <= 0) {
        return 0;
    }
    int magnitude = std::abs(num) / den;
    return num >= 0 ? magnitude : -magnitude;
}
