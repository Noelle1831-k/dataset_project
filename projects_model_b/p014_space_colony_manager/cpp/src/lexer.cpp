#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string trim_copy(const string& value) {
    size_t begin = 0;
    while (begin < value.size() && isspace(static_cast<unsigned char>(value[begin]))) {
        ++begin;
    }
    size_t end = value.size();
    while (end > begin && isspace(static_cast<unsigned char>(value[end - 1]))) {
        --end;
    }
    return value.substr(begin, end - begin);
}
}  // namespace

ParseResult engine::parse_line(const string& line) {
    ParseResult result;
    const string text = trim_copy(line);
    if (text.empty()) {
        result.blank = true;
        return result;
    }
    istringstream stream(text);
    string token;
    stream >> token;
    result.command = upper_copy(token);
    while (stream >> token) {
        const size_t first = token.find('=');
        if (first == string::npos || first == 0 || first + 1 >= token.size() ||
            token.find('=', first + 1) != string::npos) {
            result.valid = false;
            result.error = "SYNTAX";
            return result;
        }
        const string key = lower_copy(token.substr(0, first));
        const string value = token.substr(first + 1);
        if (result.args.find(key) != result.args.end()) {
            result.valid = false;
            result.error = "SYNTAX";
            return result;
        }
        result.args[key] = value;
    }
    return result;
}

bool engine::parse_int(const string& text, i64 low, i64 high, i64& out) {
    if (text.empty()) {
        return false;
    }
    size_t start = 0;
    if (text[0] == '-') {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    for (size_t index = start; index < text.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) {
            return false;
        }
    }
    char* end = nullptr;
    const long long parsed = strtoll(text.c_str(), &end, 10);
    if (end == nullptr || *end != '\0' || parsed < low || parsed > high) {
        return false;
    }
    out = static_cast<i64>(parsed);
    return true;
}

string engine::lower_copy(const string& text) {
    string result = text;
    for (char& ch : result) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return result;
}

string engine::upper_copy(const string& text) {
    string result = text;
    for (char& ch : result) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}
