#include "common.hpp"
#include <sstream>

namespace engine {

std::vector<std::string> tokenize(const std::string& line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parseInteger(const std::string& token, i64& value) {
    if (token.empty()) {
        return false;
    }
    bool negative = token[0] == '-';
    std::string body = negative ? token.substr(1) : token;
    if (body.empty() || body.size() > 12) {
        return false;
    }
    for (char ch : body) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    i64 parsed = std::strtoll(body.c_str(), nullptr, 10);
    value = negative ? -parsed : parsed;
    return true;
}

std::string upperText(const std::string& token) {
    std::string result = token;
    for (char& ch : result) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

bool validId(const std::string& token) {
    if (token.empty() || token.size() > 16) {
        return false;
    }
    if (!std::isalpha(static_cast<unsigned char>(token[0]))) {
        return false;
    }
    for (size_t index = 1; index < token.size(); ++index) {
        unsigned char ch = static_cast<unsigned char>(token[index]);
        if (!std::isalnum(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool splitFilter(const std::string& token, std::string& field,
                 std::string& op, std::string& value) {
    const std::vector<std::string> operators = {"<=", ">=", "=", "<", ">"};
    for (const std::string& candidate : operators) {
        size_t position = token.find(candidate);
        if (position != std::string::npos && position > 0 &&
            position + candidate.size() < token.size()) {
            field = token.substr(0, position);
            op = candidate;
            value = token.substr(position + candidate.size());
            return true;
        }
    }
    return false;
}

}  // namespace engine
