#include "app.hpp"

#include <algorithm>
#include <cctype>
#include <stdexcept>

using namespace std;

namespace scm {

vector<string> split_words(const string &line) {
    vector<string> words;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        size_t start = index;
        while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (start < index) {
            words.push_back(line.substr(start, index - start));
        }
    }
    return words;
}

string uppercase(const string &text) {
    string result = text;
    for (char &letter : result) {
        letter = static_cast<char>(toupper(static_cast<unsigned char>(letter)));
    }
    return result;
}

bool parse_integer(const string &token, long long low, long long high, long long &out) {
    if (token.empty()) {
        return false;
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start == token.size()) {
        return false;
    }
    for (size_t i = start; i < token.size(); i += 1) {
        if (!isdigit(static_cast<unsigned char>(token[i]))) {
            return false;
        }
    }
    long long value = 0;
    try {
        value = stoll(token);
    } catch (const exception &) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

string valid_planet(const string &token) {
    string name = uppercase(token);
    if (name == "MARS" || name == "EUROPA" || name == "TITAN") {
        return name;
    }
    return "";
}

string valid_type(const string &token) {
    string name = uppercase(token);
    if (name == "HAB" || name == "LAB" || name == "MINE"
        || name == "REACTOR" || name == "FARM") {
        return name;
    }
    return "";
}

bool require_args(const vector<string> &args, size_t count) {
    return args.size() == count;
}

}
