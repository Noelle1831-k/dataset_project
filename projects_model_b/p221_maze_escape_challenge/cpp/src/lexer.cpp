#include "common.hpp"

using namespace std;
using namespace engine;

void engine::fail(const string &code) {
    throw ProtoError{code};
}

static string trim_copy(const string &line) {
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && isspace(static_cast<unsigned char>(line[begin]))) {
        ++begin;
    }
    while (end > begin && isspace(static_cast<unsigned char>(line[end - 1]))) {
        --end;
    }
    return line.substr(begin, end - begin);
}

Parsed engine::parse_line(const string &line) {
    string clean = trim_copy(line);
    if (clean.empty()) {
        fail("SYNTAX");
    }
    istringstream stream(clean);
    Parsed parsed;
    string token;
    if (!(stream >> token)) {
        fail("SYNTAX");
    }
    for (char &ch : token) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (token.empty() || !all_of(token.begin(), token.end(), [](char ch) {
            return isalpha(static_cast<unsigned char>(ch)) != 0;
        })) {
        fail("SYNTAX");
    }
    parsed.command = token;
    while (stream >> token) {
        size_t equal = token.find('=');
        if (equal == string::npos || token.find('=', equal + 1) != string::npos) {
            fail("SYNTAX");
        }
        string key = token.substr(0, equal);
        string value = token.substr(equal + 1);
        if (key.empty() || value.empty()) {
            fail("SYNTAX");
        }
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (parsed.fields.count(key) != 0) {
            fail("SYNTAX");
        }
        parsed.fields[key] = value;
    }
    return parsed;
}

i64 engine::parse_integer(const string &value, i64 low, i64 high) {
    size_t begin = value.size() > 0 && value[0] == '-' ? 1 : 0;
    if (begin == value.size()) {
        fail("BAD_ARG");
    }
    i64 number = 0;
    for (size_t index = begin; index < value.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(value[index]))) {
            fail("BAD_ARG");
        }
        int digit = value[index] - '0';
        if (number > (numeric_limits<i64>::max() - digit) / 10) {
            fail("BAD_ARG");
        }
        number = number * 10 + digit;
    }
    if (begin == 1) {
        number = -number;
    }
    if (number < low || number > high) {
        fail("BAD_ARG");
    }
    return number;
}

pair<int, int> engine::parse_cell(const string &value, int height, int width) {
    size_t comma = value.find(',');
    if (comma == string::npos || value.find(',', comma + 1) != string::npos) {
        fail("BAD_ARG");
    }
    i64 row = parse_integer(value.substr(0, comma), 0, height - 1);
    i64 col = parse_integer(value.substr(comma + 1), 0, width - 1);
    return {static_cast<int>(row), static_cast<int>(col)};
}

string engine::parse_direction(const string &value) {
    string direction = value;
    for (char &ch : direction) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (direction != "N" && direction != "E" && direction != "S" && direction != "W") {
        fail("BAD_ARG");
    }
    return direction;
}

void engine::require_keys(const map<string, string> &fields,
                          const vector<string> &required,
                          const vector<string> &optional) {
    for (const string &key : required) {
        if (fields.count(key) == 0) {
            fail("BAD_ARG");
        }
    }
    for (const auto &entry : fields) {
        bool known = find(required.begin(), required.end(), entry.first) != required.end() ||
                     find(optional.begin(), optional.end(), entry.first) != optional.end();
        if (!known) {
            fail("SYNTAX");
        }
    }
}
