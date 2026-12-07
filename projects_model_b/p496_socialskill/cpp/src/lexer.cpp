#include "common.hpp"

namespace engine {

bool PairArgs::has(const std::string &key) const {
    return values.find(key) != values.end();
}

const std::string &PairArgs::at(const std::string &key) const {
    auto found = values.find(key);
    if (found == values.end()) throw ProtocolError("ARGS");
    return found->second;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) tokens.push_back(token);
    return tokens;
}

PairArgs parsePairs(const std::vector<std::string> &tokens,
                    const std::vector<std::string> &required,
                    const std::vector<std::string> &optional) {
    std::set<std::string> allowed;
    for (const auto &key : required) allowed.insert(key);
    for (const auto &key : optional) allowed.insert(key);
    PairArgs args;
    for (const auto &token : tokens) {
        std::size_t split = token.find('=');
        if (split == std::string::npos) throw ProtocolError("ARGS");
        std::string key = token.substr(0, split);
        std::string value = token.substr(split + 1);
        if (key.empty() || value.empty() || allowed.count(key) == 0 || args.has(key)) {
            throw ProtocolError("ARGS");
        }
        args.values[key] = value;
    }
    for (const auto &key : required) {
        if (!args.has(key)) throw ProtocolError("ARGS");
    }
    return args;
}

i64 parseInt(const std::string &raw) {
    if (raw.empty()) throw ProtocolError("VALUE");
    std::size_t index = raw[0] == '-' ? 1 : 0;
    if (index == raw.size()) throw ProtocolError("VALUE");
    for (std::size_t i = index; i < raw.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(raw[i]))) throw ProtocolError("VALUE");
    }
    errno = 0;
    char *end = nullptr;
    long long value = std::strtoll(raw.c_str(), &end, 10);
    if (errno == ERANGE || end == nullptr || *end != '\0') throw ProtocolError("VALUE");
    return value;
}

std::string validId(const std::string &raw) {
    if (raw.empty() || raw.size() > 24) throw ProtocolError("VALUE");
    for (char ch : raw) {
        if (!std::isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            throw ProtocolError("VALUE");
        }
    }
    return raw;
}

std::string validName(const std::string &raw) {
    if (raw.empty() || raw.size() > 32) throw ProtocolError("VALUE");
    for (char ch : raw) {
        if (!std::isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            throw ProtocolError("VALUE");
        }
    }
    return raw;
}

}  // namespace engine
