#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool decodeIntToken(const string& token, i64& result) {
    if (token.empty()) {
        return false;
    }
    size_t start = (token[0] == '+' || token[0] == '-') ? 1U : 0U;
    if (start == token.size()) {
        return false;
    }
    for (size_t index = start; index < token.size(); ++index) {
        if (!std::isdigit(static_cast<unsigned char>(token[index]))) {
            return false;
        }
    }
    try {
        const i64 value = std::stoll(token);
        if (value < -INT_LIMIT || value > INT_LIMIT) {
            return false;
        }
        result = value;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

string trimLine(const string& line) {
    size_t first = 0;
    while (first < line.size() && std::isspace(static_cast<unsigned char>(line[first]))) {
        ++first;
    }
    size_t last = line.size();
    while (last > first && std::isspace(static_cast<unsigned char>(line[last - 1]))) {
        --last;
    }
    return line.substr(first, last - first);
}

} // namespace

int engine::commandArity(const string& command) {
    if (command == "UNDO" || command == "BOARD" || command == "STATS" || command == "QUIT" || command == "EXIT") {
        return 0;
    }
    if (command == "SWAP") {
        return 4;
    }
    if (command == "FILTER") {
        return 1;
    }
    return command == "INIT" ? -1 : 0;
}

ParsedLine engine::parseLine(const string& line) {
    ParsedLine parsed;
    parsed.blank = false;
    parsed.error.clear();
    const string trimmed = trimLine(line);
    if (trimmed.empty()) {
        parsed.blank = true;
        return parsed;
    }
    vector<string> tokens;
    istringstream stream(trimmed);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    if (tokens.size() > static_cast<size_t>(MAX_LINE_TOKENS)) {
        parsed.command = tokens[0];
        for (char& letter : parsed.command) {
            letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
        }
        parsed.error = "SYNTAX";
        return parsed;
    }
    parsed.command = tokens[0];
    for (char& letter : parsed.command) {
        letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    }
    const string& command = parsed.command;
    const bool known = command == "INIT" || command == "SWAP" || command == "UNDO" ||
                       command == "FILTER" || command == "BOARD" || command == "STATS" ||
                       command == "QUIT" || command == "EXIT";
    if (!known) {
        parsed.error = "UNKNOWN_CMD";
        return parsed;
    }
    for (size_t index = 1; index < tokens.size(); ++index) {
        i64 value = 0;
        if (!decodeIntToken(tokens[index], value)) {
            parsed.args.clear();
            parsed.error = "SYNTAX";
            return parsed;
        }
        parsed.args.push_back(value);
    }
    return parsed;
}
