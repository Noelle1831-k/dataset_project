#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::is_scalar(const string& text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (char ch : text) {
        unsigned char uc = static_cast<unsigned char>(ch);
        if (!(isalnum(uc) != 0 || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool engine::has_arg(const Args& args, const string& key) {
    for (const auto& entry : args) {
        if (entry.first == key) {
            return true;
        }
    }
    return false;
}

const string* engine::find_arg(const Args& args, const string& key) {
    for (const auto& entry : args) {
        if (entry.first == key) {
            return &entry.second;
        }
    }
    return nullptr;
}

ParsedLine engine::parse_line(const string& raw) {
    ParsedLine line;
    istringstream stream(raw);
    vector<string> parts;
    string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    if (parts.empty()) {
        return line;
    }
    string command = parts[0];
    for (char& ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    for (char ch : command) {
        if (!(isalpha(static_cast<unsigned char>(ch)) != 0)) {
            line.code = "ERR SYNTAX";
            return line;
        }
    }
    for (size_t i = 1; i < parts.size(); ++i) {
        const string& item = parts[i];
        size_t eq = item.find('=');
        if (eq == string::npos || eq == 0 || eq + 1 == item.size()) {
            line.code = "ERR SYNTAX";
            return line;
        }
        string key = item.substr(0, eq);
        string value = item.substr(eq + 1);
        if (has_arg(line.args, key)) {
            line.code = "ERR SYNTAX";
            return line;
        }
        line.args.emplace_back(key, value);
    }
    line.ok = true;
    line.command = command;
    return line;
}

IntResult engine::require_int(const Args& args, const string& key, i64 low, i64 high) {
    IntResult result;
    const string* raw = find_arg(args, key);
    if (raw == nullptr) {
        result.code = "ERR ARG " + key;
        return result;
    }
    size_t start = (raw->size() > 0 && raw->at(0) == '-') ? 1 : 0;
    if (start >= raw->size()) {
        result.code = "ERR ARG " + key;
        return result;
    }
    for (size_t i = start; i < raw->size(); ++i) {
        if (isdigit(static_cast<unsigned char>(raw->at(i))) == 0) {
            result.code = "ERR ARG " + key;
            return result;
        }
    }
    i64 value = strtoll(raw->c_str(), nullptr, 10);
    if (value < low || value > high) {
        result.code = "ERR RANGE " + key;
        return result;
    }
    result.ok = true;
    result.value = value;
    return result;
}

IdResult engine::require_id(const Args& args, const string& key) {
    IdResult result;
    const string* raw = find_arg(args, key);
    if (raw == nullptr || !is_scalar(*raw)) {
        result.code = "ERR ARG " + key;
        return result;
    }
    result.ok = true;
    result.value = *raw;
    return result;
}

TrackResult engine::require_track(const Args& args, const vector<string>& allowed) {
    TrackResult result;
    const string* raw = find_arg(args, "track");
    if (raw == nullptr) {
        result.code = "ERR ARG track";
        return result;
    }
    for (const string& name : allowed) {
        if (name == *raw) {
            result.ok = true;
            result.value = *raw;
            return result;
        }
    }
    result.code = "ERR RANGE track";
    return result;
}

bool engine::reject_unknown(const Args& args, const vector<string>& allowed, string& stray) {
    for (const auto& entry : args) {
        bool known = false;
        for (const string& name : allowed) {
            if (entry.first == name) {
                known = true;
                break;
            }
        }
        if (!known) {
            stray = entry.first;
            return true;
        }
    }
    return false;
}
