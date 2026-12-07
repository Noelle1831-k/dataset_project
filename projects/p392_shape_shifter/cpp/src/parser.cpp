#include "app.hpp"

#include <cctype>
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

void exact_count(const std::vector<std::string> &args, std::size_t count) {
    if (args.size() != count) {
        throw ParseError("ERR SYNTAX");
    }
}

int parse_int(const std::string &token, int low, int high) {
    if (token.empty()) {
        throw ParseError("ERR ARG");
    }
    std::size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start == token.size()) {
        throw ParseError("ERR ARG");
    }
    for (std::size_t index = start; index < token.size(); ++index) {
        if (!std::isdigit(static_cast<unsigned char>(token[index]))) {
            throw ParseError("ERR ARG");
        }
    }
    long long value = 0;
    try {
        value = std::stoll(token);
    } catch (const std::exception &) {
        throw ParseError("ERR ARG");
    }
    if (value < low || value > high) {
        throw ParseError("ERR ARG");
    }
    return static_cast<int>(value);
}

InitArgs parse_init(const std::vector<std::string> &args) {
    exact_count(args, 3);
    InitArgs result;
    result.width = parse_int(args[0], 1, 12);
    result.height = parse_int(args[1], 1, 12);
    result.mask = args[2];
    if (static_cast<int>(result.mask.size()) != result.width * result.height) {
        throw ParseError("ERR ARG");
    }
    for (std::size_t index = 0; index < result.mask.size(); ++index) {
        if (result.mask[index] != '0' && result.mask[index] != '1') {
            throw ParseError("ERR ARG");
        }
    }
    return result;
}

AddArgs parse_add(const std::vector<std::string> &args) {
    exact_count(args, 3);
    AddArgs result;
    result.id = parse_int(args[0], 1, 999);
    if (args[1].size() != 1) {
        throw ParseError("ERR ARG");
    }
    result.kind = static_cast<char>(std::toupper(
        static_cast<unsigned char>(args[1][0])));
    if (result.kind != 'S' && result.kind != 'T' && result.kind != 'C') {
        throw ParseError("ERR ARG");
    }
    result.size = parse_int(args[2], 1, 4);
    return result;
}

PlaceArgs parse_place(const std::vector<std::string> &args) {
    exact_count(args, 3);
    PlaceArgs result;
    result.id = parse_int(args[0], 1, 999);
    result.x = parse_int(args[1], -50, 50);
    result.y = parse_int(args[2], -50, 50);
    return result;
}

int parse_rotate(const std::vector<std::string> &args) {
    exact_count(args, 1);
    return parse_int(args[0], 1, 999);
}

int parse_remove(const std::vector<std::string> &args) {
    exact_count(args, 1);
    return parse_int(args[0], 1, 999);
}

int parse_undo(const std::vector<std::string> &args) {
    if (args.empty()) {
        return 1;
    }
    exact_count(args, 1);
    return parse_int(args[0], 1, 99);
}

void parse_empty(const std::vector<std::string> &args) {
    exact_count(args, 0);
}
