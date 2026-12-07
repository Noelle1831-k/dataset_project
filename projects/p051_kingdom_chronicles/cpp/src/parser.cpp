#include "app.hpp"

using namespace std;

vector<string> tokenize(const string &line) {
    vector<string> out;
    string current;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        bool space = ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n'
            || ch == '\v' || ch == '\f';
        if (space) {
            if (!current.empty()) {
                out.push_back(current);
                current.clear();
            }
            continue;
        }
        current.push_back(ch);
    }
    if (!current.empty()) {
        out.push_back(current);
    }
    return out;
}

string keyword(const string &text) {
    string out;
    for (size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch + 32);
        }
        out.push_back(ch);
    }
    return out;
}

string err(const string &code) {
    return "ERR " + code;
}

bool valid_id(const string &text) {
    if (text.size() < 1 || text.size() > 16) {
        return false;
    }
    char first = text[0];
    bool letter = (first >= 'A' && first <= 'Z')
        || (first >= 'a' && first <= 'z');
    if (!letter) {
        return false;
    }
    for (size_t i = 1; i < text.size(); ++i) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!digit && !upper && !lower && ch != '_') {
            return false;
        }
    }
    return true;
}

bool parse_int(const string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    string body = text;
    bool negate = false;
    if (body[0] == '+' || body[0] == '-') {
        negate = body[0] == '-';
        body = body.substr(1);
    }
    if (body.empty() || body.size() > 9) {
        return false;
    }
    long long value = 0;
    for (size_t i = 0; i < body.size(); ++i) {
        char ch = body[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
    }
    out = negate ? -value : value;
    return true;
}

int int_in_range(const string &text, long long low, long long high,
                 long long &out) {
    long long value = 0;
    if (!parse_int(text, value)) {
        return PARSE_BAD_ARG;
    }
    if (value < low || value > high) {
        return PARSE_RANGE;
    }
    out = value;
    return PARSE_OK;
}

const char *status_code(int status) {
    if (status == PARSE_RANGE) {
        return "ARG_RANGE";
    }
    return "BAD_ARG";
}

long long bump(long long value, long long gain) {
    long long total = value + gain;
    if (total > RESOURCE_CAP) {
        return RESOURCE_CAP;
    }
    return total;
}

bool is_building(const string &name) {
    if (name == "farm") {
        return true;
    }
    if (name == "mine") {
        return true;
    }
    if (name == "lumberyard") {
        return true;
    }
    if (name == "barracks") {
        return true;
    }
    if (name == "wall") {
        return true;
    }
    return false;
}

bool is_unit(const string &name) {
    if (name == "infantry") {
        return true;
    }
    if (name == "archer") {
        return true;
    }
    if (name == "cavalry") {
        return true;
    }
    return false;
}

bool is_tech(const string &name) {
    if (name == "agriculture") {
        return true;
    }
    if (name == "metallurgy") {
        return true;
    }
    if (name == "logistics") {
        return true;
    }
    return false;
}

bool building_cost(const string &name, long long &gold, long long &wood,
                   long long &stone) {
    if (name == "farm") {
        gold = 10;
        wood = 5;
        stone = 0;
        return true;
    }
    if (name == "mine") {
        gold = 15;
        wood = 10;
        stone = 0;
        return true;
    }
    if (name == "lumberyard") {
        gold = 12;
        wood = 8;
        stone = 0;
        return true;
    }
    if (name == "barracks") {
        gold = 20;
        wood = 15;
        stone = 5;
        return true;
    }
    if (name == "wall") {
        gold = 25;
        wood = 5;
        stone = 10;
        return true;
    }
    return false;
}

bool unit_cost(const string &name, long long &gold, long long &food,
               long long &wood) {
    if (name == "infantry") {
        gold = 5;
        food = 3;
        wood = 0;
        return true;
    }
    if (name == "archer") {
        gold = 8;
        food = 4;
        wood = 2;
        return true;
    }
    if (name == "cavalry") {
        gold = 12;
        food = 6;
        wood = 4;
        return true;
    }
    return false;
}
