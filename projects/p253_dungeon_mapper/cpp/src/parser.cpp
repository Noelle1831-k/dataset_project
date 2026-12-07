#include "../src/app.hpp"
#include <sstream>

namespace app {

std::vector<std::string> splitLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t begin = 0;
    while (begin < line.size() && line[begin] == ' ') {
        begin += 1;
    }
    std::size_t end = line.size();
    while (end > begin && line[end - 1] == ' ') {
        end -= 1;
    }
    if (begin >= end) {
        return tokens;
    }
    std::istringstream stream(line.substr(begin, end - begin));
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

int parseIntToken(const std::string &token) {
    if (token.empty()) {
        throw AppError{"INT"};
    }
    std::size_t pos = 0;
    if (token[0] == '-' || token[0] == '+') {
        pos = 1;
    }
    if (pos >= token.size()) {
        throw AppError{"INT"};
    }
    while (pos < token.size()) {
        if (token[pos] < '0' || token[pos] > '9') {
            throw AppError{"INT"};
        }
        pos += 1;
    }
    long long value = std::stoll(token);
    if (value < -1000000 || value > 1000000) {
        throw AppError{"INT"};
    }
    return static_cast<int>(value);
}

bool validId(const std::string &token) {
    if (token.empty() || token.size() > 12) {
        return false;
    }
    if (token[0] < 'a' || token[0] > 'z') {
        return false;
    }
    for (std::size_t i = 1; i < token.size(); i += 1) {
        char ch = token[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(lower || digit || ch == '_')) {
            return false;
        }
    }
    return true;
}

int parseKind(const std::string &token) {
    if (token == "room") {
        return 1;
    }
    if (token == "corridor") {
        return 2;
    }
    if (token == "trap") {
        return 3;
    }
    if (token == "treasure") {
        return 4;
    }
    throw AppError{"TYPE"};
}

std::string kindName(int kind) {
    if (kind < 1 || kind > 4) {
        return "unknown";
    }
    static const char *names[] = {"room", "corridor", "trap", "treasure"};
    return names[kind - 1];
}

}
