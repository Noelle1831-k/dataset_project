#include "app.hpp"

std::vector<std::string> tokenizeLine(const std::string &line) {
    std::vector<std::string> toks;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        toks.push_back(token);
    }
    return toks;
}

bool parseInteger(const std::string &text, ll &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t pos = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        pos = 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    ll parsed = 0;
    while (pos < text.size()) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > MAX_INT) {
            return false;
        }
        pos += 1;
    }
    value = negative ? -parsed : parsed;
    return true;
}

bool validId(const std::string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool validKind(const std::string &text) {
    return text == "rect" || text == "circle" || text == "tri";
}

bool validOp(const std::string &text) {
    return text == "MOVE" || text == "SCALE" || text == "ROTATE" || text == "SKEW";
}

bool inRange(ll value, ll low, ll high) {
    return value >= low && value <= high;
}
