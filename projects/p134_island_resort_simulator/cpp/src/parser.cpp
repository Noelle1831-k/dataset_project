#include "app.hpp"
#include <algorithm>
#include <sstream>

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string part;
    while (stream >> part) {
        tokens.push_back(part);
    }
    return tokens;
}

bool parse_int(const std::string &tok, long long lo, long long hi, long long &value) {
    if (tok.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        start = 1;
    }
    if (start == tok.size()) {
        return false;
    }
    for (std::size_t i = start; i < tok.size(); ++i) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
    }
    try {
        value = std::stoll(tok);
    } catch (const std::exception &) {
        return false;
    }
    return value >= lo && value <= hi;
}

bool parse_type(const std::string &tok, std::string &value) {
    const std::string names[] = {"HOTEL", "RESTAURANT", "WATER", "SPA"};
    for (const std::string &name : names) {
        if (tok == name) {
            value = tok;
            return true;
        }
    }
    return false;
}

bool parse_pref(const std::string &tok, std::string &value) {
    if (tok == "ANY") {
        value = tok;
        return true;
    }
    return parse_type(tok, value);
}

bool command_of(const std::string &tok, std::string &value) {
    const std::string names[] = {"INIT", "BUILD", "GUEST", "STEP", "UNDO", "REPORT", "RANK", "QUIT"};
    for (const std::string &name : names) {
        if (tok == name) {
            value = tok;
            return true;
        }
    }
    return false;
}

bool arity(const std::vector<std::string> &tokens, std::size_t count) {
    return tokens.size() == count;
}
