#include "common.hpp"

#include <cctype>
#include <map>

namespace engine {
namespace {

struct CmdSpec {
    std::vector<std::string> required;
    std::vector<std::string> optional;
};

const std::unordered_map<std::string, CmdSpec> &schema() {
    static const std::unordered_map<std::string, CmdSpec> table = {
        {"DEPLOY", {{"runner", "class", "pace", "health"}, {}}},
        {"TICK", {{"n"}, {}}},
        {"RESTOCK", {{"runner", "units"}, {}}},
        {"ENGAGE", {{"runner", "zombies"}, {}}},
        {"ROLLBACK", {{"steps"}, {}}},
        {"FILTER", {{}, {"class", "status", "min_dist", "min_score", "top"}}},
        {"REPORT", {{}, {"top"}}},
        {"INSPECT", {{"runner"}, {}}},
    };
    return table;
}

bool contains(const std::vector<std::string> &values, const std::string &target) {
    return std::find(values.begin(), values.end(), target) != values.end();
}

bool is_identifier(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    if (text[0] < 'a' || text[0] > 'z') {
        return false;
    }
    for (char ch : text) {
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool bounds_of(const std::string &key, i64 &lo, i64 &hi) {
    static const std::map<std::string, std::pair<i64, i64>> table = {
        {"pace", {1, 10}}, {"health", {1, 100}}, {"n", {1, 200}}, {"units", {1, 100}},
        {"zombies", {1, 40}}, {"steps", {1, 32}}, {"min_dist", {0, 100000}},
        {"min_score", {0, 1000000}}, {"top", {1, 10}},
    };
    auto it = table.find(key);
    if (it == table.end()) {
        return false;
    }
    lo = it->second.first;
    hi = it->second.second;
    return true;
}

bool decode_int(const std::string &raw, i64 lo, i64 hi, i64 &value) {
    if (raw.empty() || raw.size() > 9) {
        return false;
    }
    i64 parsed = 0;
    for (char ch : raw) {
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
    }
    if (parsed < lo || parsed > hi) {
        return false;
    }
    value = parsed;
    return true;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (char ch : line) {
        bool gap = ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
                   ch == '\v' || ch == '\f';
        if (gap) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

std::string upper_copy(const std::string &text) {
    std::string result = text;
    for (char &ch : result) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

}  // namespace

const char *code_of(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::BadArg: return "BAD_ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::DuplicateId: return "DUPLICATE_ID";
        case Status::NotActive: return "NOT_ACTIVE";
        case Status::NoSupplies: return "NO_SUPPLIES";
        case Status::RollbackRange: return "ROLLBACK_RANGE";
        case Status::Syntax: return "SYNTAX";
        case Status::UnknownCommand: return "UNKNOWN_COMMAND";
        case Status::UnknownKey: return "UNKNOWN_KEY";
        case Status::MissingArg: return "MISSING_ARG";
    }
    return "INTERNAL";
}

Decoded decode_command(const std::string &line) {
    Decoded result;
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) {
        result.code = Status::Syntax;
        return result;
    }
    std::string command = upper_copy(tokens[0]);
    if (command == "EXIT" || command == "QUIT") {
        if (tokens.size() != 1) {
            result.code = Status::Syntax;
            return result;
        }
        result.ok = true;
        result.command = command;
        return result;
    }
    auto spec_it = schema().find(command);
    if (spec_it == schema().end()) {
        result.code = Status::UnknownCommand;
        return result;
    }
    const CmdSpec &spec = spec_it->second;
    std::map<std::string, std::string> pairs;
    for (size_t index = 1; index < tokens.size(); ++index) {
        const std::string &token = tokens[index];
        size_t eq = token.find('=');
        if (eq == std::string::npos || eq == 0 || eq + 1 == token.size() ||
            token.find('=', eq + 1) != std::string::npos) {
            result.code = Status::Syntax;
            return result;
        }
        std::string key = token.substr(0, eq);
        std::string raw = token.substr(eq + 1);
        if (!pairs.emplace(key, raw).second) {
            result.code = Status::Syntax;
            return result;
        }
    }
    for (const auto &pair : pairs) {
        bool allowed = contains(spec.required, pair.first) ||
                       contains(spec.optional, pair.first);
        if (!allowed) {
            result.code = Status::UnknownKey;
            return result;
        }
    }
    for (const std::string &key : spec.required) {
        if (pairs.find(key) == pairs.end()) {
            result.code = Status::MissingArg;
            return result;
        }
    }
    Args &args = result.args;
    for (const auto &pair : pairs) {
        const std::string &key = pair.first;
        const std::string &raw = pair.second;
        if (key == "runner") {
            if (!is_identifier(raw)) {
                result.code = Status::BadArg;
                return result;
            }
            args.runner = raw;
        } else if (key == "class") {
            if (!contains(classes(), raw)) {
                result.code = Status::BadArg;
                return result;
            }
            args.archetype = raw;
            args.has_class = true;
        } else if (key == "status") {
            if (!contains(statuses(), raw)) {
                result.code = Status::BadArg;
                return result;
            }
            args.status = raw;
            args.has_status = true;
        } else {
            i64 lo = 0;
            i64 hi = 0;
            i64 value = 0;
            if (!bounds_of(key, lo, hi) || !decode_int(raw, lo, hi, value)) {
                result.code = Status::BadArg;
                return result;
            }
            if (key == "pace") {
                args.pace = value;
            } else if (key == "health") {
                args.health = value;
            } else if (key == "n") {
                args.n = value;
            } else if (key == "units") {
                args.units = value;
            } else if (key == "zombies") {
                args.zombies = value;
            } else if (key == "steps") {
                args.steps = value;
            } else if (key == "min_dist") {
                args.min_dist = value;
                args.has_min_dist = true;
            } else if (key == "min_score") {
                args.min_score = value;
                args.has_min_score = true;
            } else if (key == "top") {
                args.top = value;
                args.has_top = true;
            }
        }
    }
    result.ok = true;
    result.command = command;
    return result;
}

}  // namespace engine
