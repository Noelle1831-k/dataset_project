#include "common.hpp"
#include <cctype>

using namespace std;
using namespace engine;

namespace {

bool is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

} // namespace

vector<string> lexer::split_line(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        size_t begin = index;
        while (index < line.size() && !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index > begin) {
            tokens.push_back(line.substr(begin, index - begin));
        }
    }
    return tokens;
}

bool lexer::parse_int(const string &text, i64 &value) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    i64 parsed = 0;
    for (; index < text.size(); ++index) {
        if (!is_digit_char(text[index])) {
            return false;
        }
        parsed = parsed * 10 + (text[index] - '0');
        if (parsed > 1000000000LL) {
            return false;
        }
    }
    value = negative ? -parsed : parsed;
    return true;
}

bool lexer::valid_id(i64 value) { return value >= 1 && value <= 999999; }
bool lexer::valid_start(i64 value) { return value >= 0 && value <= START_MAX; }
bool lexer::valid_duration(i64 value) { return value >= 1 && value <= DURATION_MAX; }
bool lexer::valid_priority(i64 value) { return value >= 1 && value <= PRIORITY_MAX; }
bool lexer::valid_steps(i64 value) { return value >= 0 && value <= ROLLBACK_MAX; }
bool lexer::valid_limit(i64 value) { return value >= 0 && value <= LIMIT_MAX; }

bool lexer::valid_name(const string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (char ch : text) {
        if (!std::isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lexer::valid_window(i64 start, i64 end) {
    return valid_start(start) && end > start && end <= DAY_MINUTES;
}
