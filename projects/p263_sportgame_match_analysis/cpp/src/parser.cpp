#include "app.hpp"

AppError::AppError(const std::string &code) : code(code) {}

const char *AppError::what() const noexcept {
    return code.c_str();
}

int parse_int(const std::string &text) {
    if (text.empty()) {
        throw AppError("ARG");
    }
    std::size_t start = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (start >= text.size()) {
        throw AppError("ARG");
    }
    long long magnitude = 0;
    for (std::size_t index = start; index < text.size(); ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            throw AppError("ARG");
        }
        magnitude = magnitude * 10 + (ch - '0');
        if (magnitude > 2147483648LL) {
            throw AppError("RANGE");
        }
    }
    long long value = negative ? -magnitude : magnitude;
    if (value < -2147483648LL || value > 2147483647LL) {
        throw AppError("RANGE");
    }
    return static_cast<int>(value);
}

int require_int(const std::string &text, int low, int high) {
    int value = parse_int(text);
    if (value < low || value > high) {
        throw AppError("RANGE");
    }
    return value;
}

std::string parse_token(const std::string &text, std::size_t limit) {
    if (text.empty() || text.size() > limit) {
        throw AppError("ARG");
    }
    for (std::size_t index = 0; index < text.size(); ++index) {
        char ch = text[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            throw AppError("ARG");
        }
    }
    return text;
}

std::string parse_sport(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        throw AppError("ARG");
    }
    for (std::size_t index = 0; index < text.size(); ++index) {
        if (text[index] < 'a' || text[index] > 'z') {
            throw AppError("ARG");
        }
    }
    return text;
}

AddFields parse_add(const std::vector<std::string> &args) {
    if (args.size() != 7) {
        throw AppError("SYNTAX");
    }
    AddFields fields;
    fields.id = parse_token(args[0], 24);
    fields.sport = parse_sport(args[1]);
    fields.player = parse_token(args[2], 32);
    fields.goals = require_int(args[3], 0, 99);
    fields.assists = require_int(args[4], 0, 99);
    fields.minutes = require_int(args[5], 0, 240);
    fields.rating = require_int(args[6], 0, 100);
    return fields;
}

UpdateFields parse_update(const std::vector<std::string> &args) {
    if (args.size() != 5) {
        throw AppError("SYNTAX");
    }
    UpdateFields fields;
    fields.id = parse_token(args[0], 24);
    fields.goals = require_int(args[1], 0, 99);
    fields.assists = require_int(args[2], 0, 99);
    fields.minutes = require_int(args[3], 0, 240);
    fields.rating = require_int(args[4], 0, 100);
    return fields;
}

std::string parse_id(const std::vector<std::string> &args) {
    if (args.size() != 1) {
        throw AppError("SYNTAX");
    }
    return parse_token(args[0], 24);
}

ListOptions parse_list(const std::vector<std::string> &args) {
    if (args.size() > 2) {
        throw AppError("SYNTAX");
    }
    ListOptions options;
    if (!args.empty()) {
        options.has_sport = true;
        options.sport = parse_sport(args[0]);
    }
    if (args.size() == 2) {
        options.has_minimum = true;
        options.minimum = require_int(args[1], 0, 100);
    }
    return options;
}

TopOptions parse_top(const std::vector<std::string> &args) {
    if (args.empty() || args.size() > 2) {
        throw AppError("SYNTAX");
    }
    TopOptions options;
    options.limit = require_int(args[0], 1, 1000);
    if (args.size() == 2) {
        options.has_sport = true;
        options.sport = parse_sport(args[1]);
    }
    return options;
}

StatsOptions parse_stats(const std::vector<std::string> &args) {
    if (args.size() > 1) {
        throw AppError("SYNTAX");
    }
    StatsOptions options;
    if (args.size() == 1) {
        options.has_sport = true;
        options.sport = parse_sport(args[0]);
    }
    return options;
}
