#include "common.hpp"

namespace engine {
namespace lexer {

namespace {
std::string trim(const std::string &raw) {
    const std::string space = " \t\r\n\v\f";
    const std::size_t first = raw.find_first_not_of(space);
    if (first == std::string::npos) {
        return "";
    }
    const std::size_t last = raw.find_last_not_of(space);
    return raw.substr(first, last - first + 1);
}

bool decodeKey(const std::string &text, std::string &out) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    out.clear();
    for (char rawChar : text) {
        char ch = rawChar;
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch - 'A' + 'a');
        }
        const bool legal = (ch >= 'a' && ch <= 'z') || ch == '_';
        if (!legal) {
            return false;
        }
        out.push_back(ch);
    }
    return out[0] >= 'a' && out[0] <= 'z';
}
}  // namespace

bool decodeInt(const std::string &text, i64 low, i64 high, i64 &out) {
    if (text.empty()) {
        return false;
    }
    std::size_t pos = 0;
    i64 sign = 1;
    if (text[pos] == '-') {
        sign = -1;
        ++pos;
    }
    if (pos >= text.size() || text.size() - pos > 15) {
        return false;
    }
    for (std::size_t index = pos; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    const i64 value = static_cast<i64>(std::stoll(text.substr(pos))) * sign;
    if (value < low || value > high) {
        return false;
    }
    out = value;
    return true;
}

bool decodeToken(const std::string &text, int low, int high, std::string &out) {
    if (static_cast<int>(text.size()) < low || static_cast<int>(text.size()) > high) {
        return false;
    }
    out.clear();
    for (std::size_t index = 0; index < text.size(); ++index) {
        char ch = text[index];
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch - 'A' + 'a');
        }
        const bool legal = (ch >= 'a' && ch <= 'z') || ch == '_' || ch == '-' ||
                           (ch >= '0' && ch <= '9');
        if (!legal) {
            return false;
        }
        if (index == 0 && !(ch >= 'a' && ch <= 'z')) {
            return false;
        }
        out.push_back(ch);
    }
    return true;
}

bool parseLine(const std::string &raw, std::string &command,
               std::map<std::string, std::string> &pairs) {
    const std::string line = trim(raw);
    if (line.empty() || line.size() > 512) {
        return false;
    }
    std::istringstream stream(line);
    std::vector<std::string> fields;
    std::string field;
    while (stream >> field) {
        fields.push_back(field);
    }
    if (fields.empty() || fields.size() > 16) {
        return false;
    }
    command.clear();
    for (char rawChar : fields[0]) {
        char ch = rawChar;
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
        if (!((ch >= 'A' && ch <= 'Z') || ch == '_')) {
            return false;
        }
        command.push_back(ch);
    }
    pairs.clear();
    for (std::size_t index = 1; index < fields.size(); ++index) {
        const std::size_t marker = fields[index].find('=');
        if (marker == std::string::npos || fields[index].find('=', marker + 1) != std::string::npos) {
            return false;
        }
        const std::string rawKey = fields[index].substr(0, marker);
        const std::string value = fields[index].substr(marker + 1);
        std::string key;
        if (value.empty() || !decodeKey(rawKey, key) || pairs.count(key) != 0) {
            return false;
        }
        pairs[key] = value;
    }
    return true;
}

bool onlyKeys(const std::map<std::string, std::string> &pairs,
              std::initializer_list<const char *> allowed) {
    for (const auto &entry : pairs) {
        bool found = false;
        for (const char *name : allowed) {
            if (entry.first == name) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

bool requireKeys(const std::map<std::string, std::string> &pairs,
                 std::initializer_list<const char *> required) {
    for (const char *name : required) {
        if (pairs.count(name) == 0) {
            return false;
        }
    }
    return true;
}

}  // namespace lexer
}  // namespace engine
