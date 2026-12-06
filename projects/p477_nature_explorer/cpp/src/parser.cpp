#include "app.hpp"

#include <cctype>
#include <sstream>

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_integer(const string &text, long long &value) {
    if (text.empty()) {
        return false;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (start == text.size()) {
        return false;
    }
    long long total = 0;
    for (size_t i = start; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > 1000000000LL) {
            return false;
        }
    }
    value = start == 1 ? -total : total;
    return true;
}

bool parse_id(const string &text, int &value) {
    long long parsed = 0;
    if (!parse_integer(text, parsed) || parsed <= 0) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parse_threshold(const string &text, int &value) {
    long long parsed = 0;
    if (!parse_integer(text, parsed) || parsed < 0 || parsed > 100) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool valid_name(const string &text) {
    if (text.size() < 1 || text.size() > 32) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        unsigned char ch = static_cast<unsigned char>(text[i]);
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool is_kind(const string &text) {
    return text == "plant" || text == "animal" ||
           text == "fungus" || text == "bird";
}

bool is_habitat(const string &text) {
    return text == "forest" || text == "meadow" || text == "wetland" ||
           text == "mountain" || text == "coast";
}

bool is_field(const string &text) {
    return text == "kind" || text == "habitat" || text == "rarity" ||
           text == "count" || text == "name";
}
