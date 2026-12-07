#include "common.hpp"

namespace engine {

void fail(Status status) {
    Failure failure{status};
    throw failure;
}

std::string statusText(Status status) {
    switch (status) {
    case Status::BadArg:
        return "ERR ARG";
    case Status::Range:
        return "ERR RANGE";
    case Status::NotFound:
        return "ERR NOTFOUND";
    case Status::Duplicate:
        return "ERR DUP";
    case Status::Empty:
        return "ERR EMPTY";
    case Status::NoRoute:
        return "ERR NOROUTE";
    case Status::Syntax:
        return "ERR SYNTAX";
    default:
        return "ERR SYNTAX";
    }
}

i64 idiv(i64 numerator, i64 denominator) {
    if (denominator == 0) {
        return 0;
    }
    return numerator / denominator;
}

bool hasKey(const std::map<std::string, std::string> &pairs, const std::string &key) {
    return pairs.find(key) != pairs.end();
}

static std::string toUpper(const std::string &text) {
    std::string out;
    out.reserve(text.size());
    for (std::size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        out.push_back(ch >= 'a' && ch <= 'z' ? static_cast<char>(ch - 32) : ch);
    }
    return out;
}

static std::string toLower(const std::string &text) {
    std::string out;
    out.reserve(text.size());
    for (std::size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        out.push_back(ch >= 'A' && ch <= 'Z' ? static_cast<char>(ch + 32) : ch);
    }
    return out;
}

static bool identifierOk(const std::string &text, std::size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); ++i) {
        char ch = text[i];
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                  (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool parseLine(const std::string &line, std::string &verb,
               std::map<std::string, std::string> &pairs) {
    pairs.clear();
    std::istringstream stream(line);
    std::string word;
    bool first = true;
    while (stream >> word) {
        if (first) {
            verb = toUpper(word);
            first = false;
            continue;
        }
        std::size_t eq = word.find('=');
        if (eq == std::string::npos || eq == 0) {
            return false;
        }
        std::string key = toLower(word.substr(0, eq));
        if (hasKey(pairs, key)) {
            return false;
        }
        pairs[key] = word.substr(eq + 1);
    }
    return !first;
}

i64 decodeInt(const std::map<std::string, std::string> &pairs, const std::string &key,
              i64 low, i64 high, bool required, i64 fallback) {
    if (!hasKey(pairs, key)) {
        if (required) {
            fail(Status::BadArg);
        }
        return fallback;
    }
    const std::string &raw = pairs.at(key);
    std::size_t start = 0;
    if (raw.size() > 1 && raw[0] == '-') {
        start = 1;
    }
    std::size_t digits = raw.size() - start;
    if (digits < 1 || digits > 12) {
        fail(Status::BadArg);
    }
    for (std::size_t i = start; i < raw.size(); ++i) {
        if (raw[i] < '0' || raw[i] > '9') {
            fail(Status::BadArg);
        }
    }
    i64 value = 0;
    {
        std::istringstream parser(raw);
        parser >> value;
    }
    if (value < low || value > high) {
        fail(Status::Range);
    }
    return value;
}

std::string decodeName(const std::map<std::string, std::string> &pairs,
                       const std::string &key, bool node) {
    if (!hasKey(pairs, key)) {
        fail(Status::BadArg);
    }
    const std::string &raw = pairs.at(key);
    if (!identifierOk(raw, node ? 16u : 24u)) {
        fail(Status::BadArg);
    }
    return raw;
}

std::string decodeEnum(const std::map<std::string, std::string> &pairs,
                       const std::string &key, const std::vector<std::string> &allowed,
                       bool required, const std::string &fallback) {
    if (!hasKey(pairs, key)) {
        if (required) {
            fail(Status::BadArg);
        }
        return fallback;
    }
    std::string value = toUpper(pairs.at(key));
    if (std::find(allowed.begin(), allowed.end(), value) == allowed.end()) {
        fail(Status::BadArg);
    }
    return value;
}

} // namespace engine
