#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::lex_split(const string &line) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

i64 engine::lex_int(const string &text, i64 low, i64 high) {
    if (text.empty()) {
        throw Failure("BAD_INT");
    }
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            throw Failure("BAD_INT");
        }
    }
    i64 value = 0;
    bool overflow = false;
    for (char ch : text) {
        value = value * 10 + (ch - '0');
        if (value > high) {
            overflow = true;
            break;
        }
    }
    if (overflow || value < low || value > high) {
        throw Failure("RANGE");
    }
    return value;
}

string engine::lex_id(const string &text) {
    if (text.empty() || text.size() > 16) {
        throw Failure("BAD_ID");
    }
    for (char ch : text) {
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            throw Failure("BAD_ID");
        }
    }
    return text;
}

string engine::lex_color(const string &text) {
    if (text.size() != 7 || text[0] != '#') {
        throw Failure("BAD_COLOR");
    }
    string result = "#";
    for (std::size_t index = 1; index < text.size(); ++index) {
        char ch = text[index];
        bool hex = (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'F') ||
                   (ch >= 'a' && ch <= 'f');
        if (!hex) {
            throw Failure("BAD_COLOR");
        }
        result.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    return result;
}

string engine::lex_direction(const string &text) {
    if (text == "horizontal" || text == "vertical" ||
        text == "diagonal" || text == "radial") {
        return text;
    }
    throw Failure("BAD_DIRECTION");
}

pair<string, string> engine::lex_pair(const string &text) {
    std::size_t first = text.find('=');
    if (first == string::npos || first == 0 || first + 1 == text.size() ||
        text.find('=', first + 1) != string::npos) {
        throw Failure("BAD_ARG");
    }
    return make_pair(text.substr(0, first), text.substr(first + 1));
}

string engine::lex_upper(const string &text) {
    string result = text;
    for (char &ch : result) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}
