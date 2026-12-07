#include "common.hpp"
#include <sstream>
using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string& line) {
    vector<string> tokens;
    string token;
    for (char ch : line) {
        if (std::isspace(static_cast<unsigned char>(ch))) {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
        } else {
            token.push_back(ch);
        }
    }
    if (!token.empty()) tokens.push_back(token);
    return tokens;
}

i64 engine::parse_integer(const string& token, i64 low, i64 high) {
    if (token.empty()) throw EngineError(Status::Syntax);
    size_t start = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (start >= token.size()) throw EngineError(Status::Syntax);
    for (size_t index = start; index < token.size(); ++index) {
        if (!std::isdigit(static_cast<unsigned char>(token[index]))) {
            throw EngineError(Status::Syntax);
        }
    }
    string digits = token.substr(start);
    if ((digits.size() > 1 && digits[0] == '0') || (negative && digits == "0")) {
        throw EngineError(Status::Syntax);
    }
    i64 value = 0;
    try {
        value = std::stoll(token);
    } catch (const std::exception&) {
        throw EngineError(Status::BadArg);
    }
    if (value < low || value > high) throw EngineError(Status::BadArg);
    return value;
}

string engine::parse_quest_id(const string& token) {
    if (token.size() < 1 || token.size() > 16) throw EngineError(Status::BadArg);
    if (!std::isalnum(static_cast<unsigned char>(token[0])) || token[0] > 127) {
        throw EngineError(Status::BadArg);
    }
    for (char ch : token.substr(1)) {
        bool allowed = std::isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-';
        if (!allowed || static_cast<unsigned char>(ch) > 127) throw EngineError(Status::BadArg);
    }
    return token;
}

vector<i64> engine::parse_targets(const string& token) {
    vector<i64> targets;
    string part;
    stringstream stream(token);
    while (std::getline(stream, part, ',')) {
        targets.push_back(parse_integer(part, 1, MAX_TARGET));
    }
    if (token.empty() || token.back() == ',') throw EngineError(Status::Syntax);
    if (targets.size() < 1 || targets.size() > static_cast<size_t>(MAX_OBJECTIVES)) {
        throw EngineError(Status::BadArg);
    }
    return targets;
}

FilterSpec engine::parse_filters(const vector<string>& tokens) {
    FilterSpec spec;
    map<string, string> raw;
    for (const string& token : tokens) {
        size_t equals = token.find('=');
        if (equals == string::npos || token.find('=', equals + 1) != string::npos ||
            equals == 0 || equals + 1 == token.size()) {
            throw EngineError(Status::Syntax);
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        if (key != "status" && key != "min" && key != "max" && key != "sort" &&
            key != "dir" && key != "limit") {
            throw EngineError(Status::BadArg);
        }
        if (raw.count(key) != 0) throw EngineError(Status::Syntax);
        raw[key] = value;
    }
    if (raw.count("status") != 0) {
        if (raw["status"] != "ACTIVE" && raw["status"] != "READY" && raw["status"] != "COMPLETED") {
            throw EngineError(Status::BadArg);
        }
        spec.has_status = true;
        spec.status = raw["status"];
    }
    if (raw.count("min") != 0) spec.min_reward = parse_integer(raw["min"], 0, MAX_REWARD);
    if (raw.count("max") != 0) spec.max_reward = parse_integer(raw["max"], 0, MAX_REWARD);
    if (spec.min_reward > spec.max_reward) throw EngineError(Status::BadArg);
    if (raw.count("sort") != 0) {
        if (raw["sort"] != "reward" && raw["sort"] != "progress" && raw["sort"] != "id") {
            throw EngineError(Status::BadArg);
        }
        spec.sort_key = raw["sort"];
    }
    if (raw.count("dir") != 0) {
        if (raw["dir"] != "asc" && raw["dir"] != "desc") throw EngineError(Status::BadArg);
        spec.direction = raw["dir"];
    }
    if (raw.count("limit") != 0) spec.limit = parse_integer(raw["limit"], 1, MAX_LIMIT);
    return spec;
}
