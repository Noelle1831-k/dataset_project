#include "common.hpp"
using namespace std;
using namespace engine;

static string trim(const string& text) {
    size_t first = text.find_first_not_of(" \t\r\n\f\v");
    if (first == string::npos) {
        return "";
    }
    size_t last = text.find_last_not_of(" \t\r\n\f\v");
    return text.substr(first, last - first + 1);
}

ParsedLine engine::parse_line(const string& line) {
    ParsedLine result;
    string text = trim(line);
    if (text.empty()) {
        result.blank = true;
        return result;
    }
    vector<string> parts;
    size_t start = 0;
    while (start < text.size()) {
        size_t end = text.find_first_of(" \t\r\n\f\v", start);
        if (end == string::npos) {
            end = text.size();
        }
        parts.push_back(text.substr(start, end - start));
        start = end;
        while (start < text.size() && isspace(static_cast<unsigned char>(text[start]))) {
            ++start;
        }
    }
    result.command = parts[0];
    for (char& character : result.command) {
        character = static_cast<char>(toupper(static_cast<unsigned char>(character)));
    }
    for (size_t index = 1; index < parts.size(); ++index) {
        size_t split = parts[index].find('=');
        if (split == string::npos) {
            result.error = "SYNTAX";
            result.args.clear();
            return result;
        }
        string key = parts[index].substr(0, split);
        string value = parts[index].substr(split + 1);
        for (char& character : key) {
            character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
        }
        if (key.empty() || value.empty() || result.args.count(key) > 0) {
            result.error = "SYNTAX";
            result.args.clear();
            return result;
        }
        result.args[key] = value;
    }
    return result;
}

string engine::unknown_arg(const Args& args, initializer_list<const char*> allowed) {
    for (const auto& item : args) {
        bool known = false;
        for (const char* key : allowed) {
            if (item.first == key) {
                known = true;
                break;
            }
        }
        if (!known) {
            return item.first;
        }
    }
    return "";
}

string engine::as_int(const Args& args, const string& key, i64 low, i64 high,
                      bool required, i64& out) {
    auto found = args.find(key);
    if (found == args.end()) {
        return required ? "MISSING_ARG" : "";
    }
    const string& raw = found->second;
    if (raw.empty()) {
        return "BAD_INT";
    }
    i64 value = 0;
    for (char character : raw) {
        if (!isdigit(static_cast<unsigned char>(character))) {
            return "BAD_INT";
        }
        value = value * 10 + (character - '0');
        if (value > 1000000000LL) {
            return "BAD_RANGE";
        }
    }
    if (value < low || value > high) {
        return "BAD_RANGE";
    }
    out = value;
    return "";
}

string engine::as_sport(const Args& args, string& out) {
    auto found = args.find("sport");
    if (found == args.end()) {
        return "MISSING_ARG";
    }
    string value = found->second;
    for (char& character : value) {
        character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
    }
    static const vector<string> sports = {"running", "soccer", "basketball",
                                          "swimming", "cycling", "tennis"};
    if (find(sports.begin(), sports.end(), value) == sports.end()) {
        return "BAD_SPORT";
    }
    out = value;
    return "";
}

string engine::as_token(const Args& args, const string& key, string& out) {
    auto found = args.find(key);
    if (found == args.end()) {
        return "MISSING_ARG";
    }
    if (!is_token(found->second)) {
        return "BAD_TOKEN";
    }
    out = found->second;
    return "";
}
