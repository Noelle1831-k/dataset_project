#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
bool ascii_alpha(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool id_char(char ch) {
    return ascii_alpha(ch) || ascii_digit(ch) || ch == '_' || ch == '-';
}

bool space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\f' || ch == '\v';
}
}  // namespace

vector<string> engine::tokenize(const string &raw) {
    string text = raw;
    size_t first = 0;
    while (first < text.size() && space_char(text[first])) first += 1;
    size_t last = text.size();
    while (last > first && space_char(text[last - 1])) last -= 1;
    if (first == last) return {};
    vector<string> parts;
    size_t index = first;
    while (index < last) {
        while (index < last && space_char(text[index])) index += 1;
        if (index >= last) break;
        size_t begin = index;
        while (index < last && !space_char(text[index])) index += 1;
        parts.push_back(text.substr(begin, index - begin));
    }
    if (parts.size() > 12) fail(Status::BadArg, "BAD_SYNTAX");
    for (const string &part : parts) {
        if (part.size() > 96) fail(Status::BadArg, "BAD_SYNTAX");
        for (char ch : part) {
            if (static_cast<unsigned char>(ch) < 33 || static_cast<unsigned char>(ch) > 126) {
                fail(Status::BadArg, "BAD_SYNTAX");
            }
        }
    }
    return parts;
}

string engine::parse_id(const string &value) {
    if (value.empty() || value.size() > 24 || !ascii_alpha(value[0])) {
        if (value.empty() || value.size() > 24 || !ascii_digit(value[0])) {
            fail(Status::BadArg, "BAD_ID");
        }
    }
    for (char ch : value) {
        if (!id_char(ch)) fail(Status::BadArg, "BAD_ID");
    }
    return value;
}

string engine::parse_text(const string &value, const string &code) {
    if (value.empty() || value.size() > 48) fail(Status::BadArg, code);
    for (char ch : value) {
        if (static_cast<unsigned char>(ch) < 33 || static_cast<unsigned char>(ch) > 126 || ch == '=') {
            fail(Status::BadArg, code);
        }
    }
    return value;
}

i64 engine::parse_integer(const string &value, i64 minimum, i64 maximum) {
    if (value.empty()) fail(Status::BadArg, "BAD_VALUE");
    size_t index = 0;
    i64 sign = 1;
    if (value[0] == '+' || value[0] == '-') {
        if (value[0] == '-') sign = -1;
        index = 1;
    }
    if (index >= value.size()) fail(Status::BadArg, "BAD_VALUE");
    i64 total = 0;
    for (; index < value.size(); index += 1) {
        if (!ascii_digit(value[index])) fail(Status::BadArg, "BAD_VALUE");
        total = total * 10 + static_cast<i64>(value[index] - '0');
        if (total > 1000000000LL) fail(Status::BadArg, "BAD_VALUE");
    }
    i64 number = sign * total;
    if (number < minimum || number > maximum) fail(Status::BadArg, "BAD_VALUE");
    return number;
}

pair<string, string> engine::split_pair(const string &token) {
    size_t at = token.find('=');
    if (at == string::npos) fail(Status::BadArg, "BAD_SYNTAX");
    string key = token.substr(0, at);
    string value = token.substr(at + 1);
    if (key.empty() || value.empty()) fail(Status::BadArg, "BAD_SYNTAX");
    if (!(key[0] >= 'a' && key[0] <= 'z')) fail(Status::BadArg, "BAD_SYNTAX");
    for (char ch : key) {
        if (!(ch >= 'a' && ch <= 'z') && ch != '_') fail(Status::BadArg, "BAD_SYNTAX");
    }
    return make_pair(key, value);
}
