#include "common.hpp"
using namespace std;
namespace engine {

bool Fields::has(const string& key) const {
    for (const auto& entry : data) {
        if (entry.first == key) return true;
    }
    return false;
}

string Fields::get(const string& key) const {
    for (const auto& entry : data) {
        if (entry.first == key) return entry.second;
    }
    return "";
}

string upper_copy(const string& text) {
    string result = text;
    for (char& ch : result) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return result;
}

std::string normalize_id(const std::string& raw) {
    std::string text = upper_copy(raw);
    if (text.empty() || text.size() > 16) return "";
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') return "";
    }
    return text;
}

bool decode_int(const std::string& raw, i64& value) {
    if (raw.empty()) return false;
    std::size_t start = (raw[0] == '-') ? 1 : 0;
    if (start == raw.size()) return false;
    for (std::size_t i = start; i < raw.size(); ++i) {
        if (raw[i] < '0' || raw[i] > '9') return false;
    }
    try {
        value = std::stoll(raw);
    } catch (const std::exception&) {
        return false;
    }
    return true;
}

std::string code_name(Code code) {
    switch (code) {
        case Code::BadArg: return "BAD_ARG";
        case Code::NotFound: return "NOT_FOUND";
        case Code::Conflict: return "CONFLICT";
        case Code::Empty: return "EMPTY";
        case Code::State: return "STATE";
        case Code::Syntax: return "SYNTAX";
        case Code::Unknown: return "UNKNOWN_COMMAND";
        default: return "OK";
    }
}

Parsed parse_line(const std::string& line) {
    Parsed parsed;
    std::string text;
    for (char ch : line) {
        if (!isspace(static_cast<unsigned char>(ch))) { text += ch; }
        else if (!text.empty() && text.back() != ' ') { text += ' '; }
    }
    while (!text.empty() && text.back() == ' ') text.pop_back();
    if (text.empty() || text.size() > 512) return parsed;
    std::istringstream stream(text);
    std::vector<std::string> parts;
    std::string token;
    while (stream >> token) {
        parts.push_back(token);
        if (parts.size() > 24) return parsed;
    }
    parsed.cmd = upper_copy(parts[0]);
    for (std::size_t i = 1; i < parts.size(); ++i) {
        const std::string& item = parts[i];
        std::size_t pos = item.find('=');
        if (pos == std::string::npos || pos == 0 || pos + 1 == item.size() || item.find('=', pos + 1) != std::string::npos) {
            return Parsed{};
        }
        std::string key = item.substr(0, pos);
        for (char& ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        if (parsed.fields.has(key)) return Parsed{};
        parsed.fields.data.push_back({key, item.substr(pos + 1)});
    }
    parsed.ok = true;
    return parsed;
}

}  // namespace engine
