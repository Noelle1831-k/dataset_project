#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::identifier_ok(const std::string& text) {
    if (text.empty() || text.size() > 32) return false;
    for (unsigned char ch : text) {
        if (!isalnum(ch) && ch != '_' && ch != '.' && ch != '-') return false;
    }
    return true;
}

bool engine::parse_integer(const std::string& text, i64& value) {
    if (text.empty()) return false;
    size_t index = 0;
    if (text[0] == '+' || text[0] == '-') index = 1;
    if (index == text.size()) return false;
    for (size_t i = index; i < text.size(); ++i) {
        if (!isdigit(static_cast<unsigned char>(text[i]))) return false;
    }
    try {
        value = stoll(text);
    } catch (const exception&) {
        return false;
    }
    return true;
}

IntResult engine::decode_int(const Pairs& pairs, const string& key, i64 low, i64 high) {
    auto found = pairs.find(key);
    if (found == pairs.end()) return {false, 0, "ERR MISSING_ARG"};
    i64 value = 0;
    if (!parse_integer(found->second, value)) return {false, 0, "ERR TYPE"};
    if (value < low || value > high) return {false, 0, "ERR RANGE"};
    return {true, value, ""};
}

IntResult engine::decode_optional_int(const Pairs& pairs, const string& key, i64 low,
                                      i64 high, i64 fallback) {
    if (pairs.find(key) == pairs.end()) return {true, fallback, ""};
    return decode_int(pairs, key, low, high);
}

string engine::reject_unknown(const Pairs& pairs, const vector<string>& allowed) {
    for (const auto& entry : pairs) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            return "ERR UNKNOWN_ARG";
        }
    }
    return "";
}

string engine::has_only_keys(const Pairs& pairs, const vector<string>& keys) {
    for (const auto& key : keys) {
        if (pairs.find(key) == pairs.end()) return "ERR MISSING_ARG";
    }
    if (pairs.size() != keys.size()) return "ERR UNKNOWN_ARG";
    return "";
}

ParsedCommand engine::parse_request(const string& line) {
    ParsedCommand result;
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) tokens.push_back(token);
    if (tokens.empty()) return result;
    result.status = Status::Ok;
    result.command = tokens[0];
    for (char& ch : result.command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    for (size_t i = 1; i < tokens.size(); ++i) {
        const string& item = tokens[i];
        size_t cut = item.find('=');
        if (cut == string::npos || item.find('=', cut + 1) != string::npos ||
            cut == 0 || cut + 1 == item.size()) {
            result.status = Status::BadArg;
            result.error = "ERR SYNTAX";
            return result;
        }
        string key = item.substr(0, cut);
        if (result.pairs.find(key) != result.pairs.end()) {
            result.status = Status::BadArg;
            result.error = "ERR SYNTAX";
            return result;
        }
        result.pairs[key] = item.substr(cut + 1);
    }
    return result;
}
