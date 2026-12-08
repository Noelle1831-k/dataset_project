#include "common.hpp"

namespace engine {
namespace {
std::string trim(const std::string& text) {
    std::size_t first = 0;
    while (first < text.size() && std::isspace(static_cast<unsigned char>(text[first]))) {
        ++first;
    }
    std::size_t last = text.size();
    while (last > first && std::isspace(static_cast<unsigned char>(text[last - 1]))) {
        --last;
    }
    return text.substr(first, last - first);
}

bool alpha_word(const std::string& word) {
    if (word.empty()) return false;
    for (char ch : word) {
        if (!std::isalpha(static_cast<unsigned char>(ch))) return false;
    }
    return true;
}
}  // namespace

ParseResult parse_line(const std::string& line) {
    ParseResult out;
    const std::string text = trim(line);
    if (text.empty()) {
        out.blank = true;
        return out;
    }
    if (text.size() > 240) {
        out.status = Status::Syntax;
        return out;
    }
    std::vector<std::string> parts;
    std::size_t start = 0;
    while (start < text.size()) {
        std::size_t end = start;
        while (end < text.size() && !std::isspace(static_cast<unsigned char>(text[end]))) ++end;
        parts.push_back(text.substr(start, end - start));
        start = end;
        while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start]))) ++start;
    }
    if (parts.empty() || !alpha_word(parts[0])) {
        out.status = Status::Syntax;
        return out;
    }
    out.command = parts[0];
    for (char& ch : out.command) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    for (std::size_t i = 1; i < parts.size(); ++i) {
        const std::size_t split = parts[i].find('=');
        if (split == std::string::npos || split != parts[i].rfind('=')) {
            out.status = Status::Syntax;
            return out;
        }
        std::string key = parts[i].substr(0, split);
        const std::string value = parts[i].substr(split + 1);
        if (!alpha_word(key) || value.empty() || out.fields.count(key) != 0) {
            out.status = Status::Syntax;
            return out;
        }
        for (char& ch : key) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        out.fields[key] = value;
    }
    return out;
}

bool decode_int(const std::string& text, i64& value) {
    if (text.empty()) return false;
    const bool negative = text[0] == '-';
    const std::string body = negative ? text.substr(1) : text;
    if (body.empty() || body.size() > 9 || (negative && body == "0")) return false;
    for (char ch : body) {
        if (!std::isdigit(static_cast<unsigned char>(ch))) return false;
    }
    try {
        value = std::stoll(text);
    } catch (const std::exception&) {
        return false;
    }
    return true;
}

bool decode_word(const std::string& text, std::string& value) {
    if (text.empty() || text.size() > 16) return false;
    if (!std::isalpha(static_cast<unsigned char>(text[0])) && text[0] != '_') return false;
    for (char ch : text) {
        if (!std::isalnum(static_cast<unsigned char>(ch)) && ch != '_') return false;
    }
    value = text;
    return true;
}

std::string require_keys(const std::map<std::string, std::string>& fields,
                         const std::vector<std::string>& required,
                         const std::vector<std::string>& optional) {
    for (const std::string& key : required) {
        if (fields.count(key) == 0) return "ARG";
    }
    for (const auto& item : fields) {
        if (std::find(required.begin(), required.end(), item.first) == required.end() &&
            std::find(optional.begin(), optional.end(), item.first) == optional.end()) {
            return "ARG";
        }
    }
    return "";
}
}  // namespace engine
