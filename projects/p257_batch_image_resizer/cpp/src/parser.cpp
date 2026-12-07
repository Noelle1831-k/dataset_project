#include "app.hpp"

static bool isDigitChar(char value) {
    return value >= '0' && value <= '9';
}

long long parseInteger(const std::string &token) {
    if (token.empty()) {
        throw CliError("BAD_INT");
    }
    std::size_t index = 0;
    int sign = 1;
    if (token[index] == '+' || token[index] == '-') {
        if (token[index] == '-') {
            sign = -1;
        }
        index += 1;
    }
    if (index == token.size()) {
        throw CliError("BAD_INT");
    }
    long long value = 0;
    while (index < token.size()) {
        if (!isDigitChar(token[index])) {
            throw CliError("BAD_INT");
        }
        value = value * 10 + (token[index] - '0');
        if (value > 2000000000LL) {
            throw CliError("BAD_INT");
        }
        index += 1;
    }
    return value * sign;
}

int parseId(const std::string &token) {
    long long value = parseInteger(token);
    if (value < 1 || value > 999999) {
        throw CliError("BAD_ID");
    }
    return static_cast<int>(value);
}

int parseDimension(const std::string &token) {
    long long value = parseInteger(token);
    if (value < 1 || value > 10000) {
        throw CliError("BAD_DIMENSION");
    }
    return static_cast<int>(value);
}

std::string parseFormat(const std::string &token) {
    std::string value = token;
    for (std::size_t i = 0; i < value.size(); i += 1) {
        value[i] = static_cast<char>(std::toupper(value[i]));
    }
    if (value != "JPEG" && value != "PNG" && value != "GIF") {
        throw CliError("BAD_FORMAT");
    }
    return value;
}

std::string parseMode(const std::string &token) {
    std::string value = token;
    for (std::size_t i = 0; i < value.size(); i += 1) {
        value[i] = static_cast<char>(std::toupper(value[i]));
    }
    if (value != "FIT" && value != "FILL" && value != "STRETCH") {
        throw CliError("BAD_MODE");
    }
    return value;
}

std::string parseAlgo(const std::string &token) {
    std::string value = token;
    for (std::size_t i = 0; i < value.size(); i += 1) {
        value[i] = static_cast<char>(std::toupper(value[i]));
    }
    if (value != "NEAREST" && value != "BILINEAR" && value != "LANCZOS") {
        throw CliError("BAD_ALGO");
    }
    return value;
}

ParsedCommand parseCommand(const std::string &line) {
    ParsedCommand parsed;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        if (parsed.command.empty()) {
            parsed.command = token;
            for (std::size_t i = 0; i < parsed.command.size(); i += 1) {
                parsed.command[i] = static_cast<char>(std::toupper(parsed.command[i]));
            }
        } else {
            parsed.args.push_back(token);
        }
    }
    if (parsed.command.empty()) {
        return parsed;
    }
    std::string command = parsed.command;
    int expected = -1;
    if (command == "ADD") {
        expected = 6;
    } else if (command == "SET") {
        expected = 3;
    } else if (command == "RESIZE" || command == "DEL" || command == "RANK") {
        expected = 1;
    } else if (command == "UNDO" || command == "STATS") {
        expected = 0;
    } else if (command == "LIST" || command == "QUIT") {
        expected = -2;
    } else {
        throw CliError("UNKNOWN_COMMAND");
    }
    if (expected >= 0 && static_cast<int>(parsed.args.size()) != expected) {
        throw CliError("ARG_COUNT");
    }
    if (command == "LIST" && parsed.args.size() > 1) {
        throw CliError("ARG_COUNT");
    }
    if (command == "QUIT" && !parsed.args.empty()) {
        throw CliError("ARG_COUNT");
    }
    return parsed;
}

bool isMutation(const std::string &command) {
    return command == "ADD" || command == "SET" ||
           command == "RESIZE" || command == "DEL";
}
