#include "common.hpp"

namespace engine {

static bool is_key_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
}

static bool is_word_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

bool lex_tokenize(const std::string &line, ParsedLine &parsed, std::string &error) {
    std::istringstream stream(line);
    std::string token;
    parsed.command.clear();
    parsed.args.clear();
    if (!(stream >> token)) {
        return true;
    }
    parsed.command = token;
    std::transform(parsed.command.begin(), parsed.command.end(), parsed.command.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
    while (stream >> token) {
        std::size_t first = token.find('=');
        if (first == std::string::npos || first != token.rfind('=') ||
            first == 0 || first + 1 >= token.size()) {
            error = "SYNTAX";
            return false;
        }
        std::string key = token.substr(0, first);
        for (char ch : key) {
            if (!is_key_char(ch)) {
                error = "SYNTAX";
                return false;
            }
        }
        if (parsed.args.find(key) != parsed.args.end()) {
            error = "SYNTAX";
            return false;
        }
        parsed.args[key] = token.substr(first + 1);
    }
    return true;
}

bool lex_decode_int(const std::string &token, i64 &value) {
    if (token.empty()) {
        return false;
    }
    std::size_t start = token[0] == '-' ? 1 : 0;
    if (start == token.size()) {
        return false;
    }
    for (std::size_t i = start; i < token.size(); ++i) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
    }
    try {
        value = std::stoll(token);
        return true;
    } catch (const std::exception &) {
        return false;
    }
}

bool lex_decode_word(const std::string &token, std::size_t limit, std::string &value) {
    if (token.empty() || token.size() > limit) {
        return false;
    }
    for (char ch : token) {
        if (!is_word_char(ch)) {
            return false;
        }
    }
    value = token;
    return true;
}

bool lex_check_keys(const Args &args, const std::vector<std::string> &allowed,
                    const std::vector<std::string> &required, std::string &error) {
    for (const auto &item : args) {
        if (std::find(allowed.begin(), allowed.end(), item.first) == allowed.end()) {
            error = "SYNTAX";
            return false;
        }
    }
    for (const auto &key : required) {
        if (args.find(key) == args.end()) {
            error = "ARG";
            return false;
        }
    }
    return true;
}

bool lex_bounded(const Args &args, const std::string &key, i64 low, i64 high,
                 i64 &value, std::string &error) {
    auto item = args.find(key);
    if (item == args.end()) {
        error = "ARG";
        return false;
    }
    i64 decoded = 0;
    if (!lex_decode_int(item->second, decoded) || decoded < low || decoded > high) {
        error = "ARG";
        return false;
    }
    value = decoded;
    return true;
}

bool lex_bounded_default(const Args &args, const std::string &key, i64 low,
                         i64 high, i64 fallback, i64 &value, std::string &error) {
    if (args.find(key) == args.end()) {
        value = fallback;
        return true;
    }
    return lex_bounded(args, key, low, high, value, error);
}

bool lex_metric_name(const Args &args, std::string &metric) {
    auto item = args.find("metric");
    if (item == args.end()) {
        return false;
    }
    metric = item->second;
    std::transform(metric.begin(), metric.end(), metric.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return metric == "speed" || metric == "agility" || metric == "accuracy";
}

} // namespace engine
