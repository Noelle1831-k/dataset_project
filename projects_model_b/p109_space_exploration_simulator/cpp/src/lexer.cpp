#include "common.hpp"
#include <cctype>
using namespace std;
using namespace engine;

vector<string> lex::tokenize(const string &line) {
    vector<string> tokens;
    istringstream reader(line);
    string token;
    while (reader >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

ParsedInt lex::parse_int(const string &token, int low, int high) {
    if (token.empty()) return {false, 0, Status::Syntax};
    size_t pos = 0;
    bool negative = false;
    if (token[pos] == '-') {
        negative = true;
        ++pos;
    }
    if (pos >= token.size()) return {false, 0, Status::Syntax};
    if (token[pos] == '0') {
        if (pos + 1 != token.size()) return {false, 0, Status::Syntax};
        ++pos;
    } else if (token[pos] >= '1' && token[pos] <= '9') {
        while (pos < token.size() && token[pos] >= '0' && token[pos] <= '9') ++pos;
    } else {
        return {false, 0, Status::Syntax};
    }
    if (pos != token.size()) return {false, 0, Status::Syntax};
    i64 number = 0;
    for (char ch : token) {
        if (ch < '0' || ch > '9') continue;
        number = number * 10 + (ch - '0');
        if (number > 1000000) number = 1000000;
    }
    int value = static_cast<int>(negative ? -number : number);
    if (value < low || value > high) return {false, 0, Status::Range};
    return {true, value, Status::Ok};
}

bool lex::parse_id(const string &token) {
    if (token.size() < 3 || token.size() > 12) return false;
    if (token[0] < 'a' || token[0] > 'z') return false;
    for (char ch : token) {
        bool valid = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!valid) return false;
    }
    return true;
}

bool lex::parse_kind(const string &token, PlanetKind &kind) {
    if (token == "rocky") { kind = PlanetKind::Rocky; return true; }
    if (token == "gas") { kind = PlanetKind::Gas; return true; }
    if (token == "ice") { kind = PlanetKind::Ice; return true; }
    return false;
}

bool lex::parse_field(const string &token, Field &field) {
    if (token == "resource") { field = Field::Resource; return true; }
    if (token == "danger") { field = Field::Danger; return true; }
    if (token == "civ") { field = Field::Civ; return true; }
    if (token == "fleet") { field = Field::Fleet; return true; }
    if (token == "tech") { field = Field::Tech; return true; }
    if (token == "score") { field = Field::Score; return true; }
    return false;
}

bool lex::parse_op(const string &token, Compare &op) {
    if (token == "lt") { op = Compare::Lt; return true; }
    if (token == "le") { op = Compare::Le; return true; }
    if (token == "gt") { op = Compare::Gt; return true; }
    if (token == "ge") { op = Compare::Ge; return true; }
    if (token == "eq") { op = Compare::Eq; return true; }
    return false;
}
