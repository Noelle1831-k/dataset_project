#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::lex_parse(const string &raw, LexLine &line) {
    line.command.clear();
    line.fields.clear();
    size_t begin = 0;
    size_t end = raw.size();
    while (begin < end && isspace(static_cast<unsigned char>(raw[begin]))) {
        ++begin;
    }
    while (end > begin && isspace(static_cast<unsigned char>(raw[end - 1]))) {
        --end;
    }
    if (begin == end) {
        return false;
    }
    size_t cursor = begin;
    while (cursor < end && !isspace(static_cast<unsigned char>(raw[cursor]))) {
        ++cursor;
    }
    line.command = raw.substr(begin, cursor - begin);
    for (char &letter : line.command) {
        letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));
    }
    while (cursor < end) {
        while (cursor < end && isspace(static_cast<unsigned char>(raw[cursor]))) {
            ++cursor;
        }
        size_t stop = cursor;
        while (stop < end && !isspace(static_cast<unsigned char>(raw[stop]))) {
            ++stop;
        }
        if (stop == cursor) {
            break;
        }
        string token = raw.substr(cursor, stop - cursor);
        size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 || equals + 1 >= token.size()
            || token.find('=', equals + 1) != string::npos) {
            throw invalid_argument("bad token");
        }
        string key = token.substr(0, equals);
        for (char &letter : key) {
            letter = static_cast<char>(tolower(static_cast<unsigned char>(letter)));
        }
        if (line.fields.count(key) != 0) {
            throw invalid_argument("duplicate key");
        }
        line.fields[key] = token.substr(equals + 1);
        cursor = stop;
    }
    return true;
}

i64 engine::lex_int(const string &raw, i64 low, i64 high, const char *name) {
    if (raw.empty()) {
        throw invalid_argument(name);
    }
    size_t index = 0;
    bool negative = false;
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        index = 1;
    }
    if (index == raw.size()) {
        throw invalid_argument(name);
    }
    i64 value = 0;
    for (; index < raw.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(raw[index]))) {
            throw invalid_argument(name);
        }
        int digit = raw[index] - '0';
        if (value > (LLONG_MAX - digit) / 10) {
            throw invalid_argument(name);
        }
        value = value * 10 + digit;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        throw invalid_argument(name);
    }
    return value;
}

string engine::lex_id(const string &raw) {
    if (raw.empty() || raw.size() > 15) {
        throw invalid_argument("id");
    }
    for (char letter : raw) {
        if (!isalnum(static_cast<unsigned char>(letter))
            && letter != '_' && letter != '-') {
            throw invalid_argument("id");
        }
    }
    return raw;
}

vector<string> engine::lex_fields(
    const LexLine &line, initializer_list<const char *> required) {
    if (line.fields.size() != required.size()) {
        throw invalid_argument("field count");
    }
    vector<string> values;
    for (const char *name : required) {
        auto found = line.fields.find(name);
        if (found == line.fields.end()) {
            throw invalid_argument("missing field");
        }
        values.push_back(found->second);
    }
    return values;
}

void engine::lex_no_fields(const LexLine &line) {
    if (!line.fields.empty()) {
        throw invalid_argument("unexpected fields");
    }
}
