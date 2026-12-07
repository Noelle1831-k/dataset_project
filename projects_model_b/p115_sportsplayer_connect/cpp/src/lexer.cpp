#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string& line) {
    vector<string> tokens;
    istringstream input(line);
    string token;
    while (input >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool engine::parse_int(const string& raw, i64 low, i64 high, i64& value) {
    if (raw.empty() || raw.size() > 9) {
        return false;
    }
    for (char ch : raw) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    i64 decoded = 0;
    try {
        decoded = stoll(raw);
    } catch (const exception&) {
        return false;
    }
    if (decoded < low || decoded > high) {
        return false;
    }
    value = decoded;
    return true;
}

bool engine::parse_assignment(const string& token, string& field, string& value) {
    size_t equal = token.find('=');
    if (equal == string::npos || token.find('=', equal + 1) != string::npos) {
        return false;
    }
    field = token.substr(0, equal);
    value = token.substr(equal + 1);
    if (value.empty() || find(FIELDS.begin(), FIELDS.end(), field) == FIELDS.end()) {
        return false;
    }
    return true;
}

bool engine::is_name(const string& raw) {
    if (raw.size() < 1 || raw.size() > 16) {
        return false;
    }
    for (char ch : raw) {
        unsigned char code = static_cast<unsigned char>(ch);
        if (!isalpha(code) || code > 127) {
            return false;
        }
    }
    return true;
}

bool engine::is_sport(const string& raw) {
    return find(SPORTS.begin(), SPORTS.end(), raw) != SPORTS.end();
}
