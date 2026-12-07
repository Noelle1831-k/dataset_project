#include "common.hpp"

using namespace std;

namespace engine {

namespace {
const vector<string> kSports = {"basketball", "football", "baseball", "hockey"};
const vector<string> kRoles = {
    "guard", "forward", "center", "pitcher", "catcher",
    "goalie", "defender", "striker", "winger", "quarterback"
};

bool contains(const vector<string> &values, const string &needle) {
    for (const string &value : values) {
        if (value == needle) return true;
    }
    return false;
}
}  // namespace

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) ++index;
        size_t start = index;
        while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) ++index;
        if (start < index) tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parse_int(const string &text, i64 low, i64 high, i64 &value, string &error) {
    if (text.empty()) { error = "BAD_TYPE"; return false; }
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start >= text.size()) { error = "BAD_TYPE"; return false; }
    bool overflow = false;
    i64 magnitude = 0;
    for (size_t i = start; i < text.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) {
            error = "BAD_TYPE";
            return false;
        }
        i64 digit = text[i] - '0';
        if (magnitude > (numeric_limits<i64>::max() - digit) / 10) {
            overflow = true;
        } else {
            magnitude = magnitude * 10 + digit;
        }
    }
    if (overflow) { error = "RANGE"; return false; }
    i64 signed_value = (text[0] == '-') ? -magnitude : magnitude;
    if (signed_value < low || signed_value > high) { error = "RANGE"; return false; }
    value = signed_value;
    return true;
}

bool parse_word(const string &text, size_t low, size_t high, string &word, string &error) {
    if (text.empty()) { error = "BAD_TYPE"; return false; }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch))) { error = "BAD_TYPE"; return false; }
    }
    if (text.size() < low || text.size() > high) { error = "RANGE"; return false; }
    word = text;
    return true;
}

bool require_sport(const string &text, string &error) {
    if (!contains(kSports, text)) { error = "UNKNOWN"; return false; }
    return true;
}

bool require_role(const string &text, string &error) {
    if (!contains(kRoles, text)) { error = "UNKNOWN"; return false; }
    return true;
}

}  // namespace engine
