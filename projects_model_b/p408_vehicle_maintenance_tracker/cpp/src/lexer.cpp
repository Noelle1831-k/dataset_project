#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool is_ascii_letter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

bool valid_command(const string& text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        if (ch < 'A' || ch > 'Z') {
            return false;
        }
    }
    return true;
}

bool valid_key(const string& text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        if (!(is_ascii_letter(ch) || (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}
}  // namespace

bool engine::parse_line(const string& line, Parsed& parsed) {
    parsed.command.clear();
    parsed.args.clear();
    size_t start = 0;
    vector<string> tokens;
    while (start < line.size()) {
        while (start < line.size() && isspace(static_cast<unsigned char>(line[start]))) {
            ++start;
        }
        size_t end = start;
        while (end < line.size() && !isspace(static_cast<unsigned char>(line[end]))) {
            ++end;
        }
        if (end > start) {
            tokens.push_back(line.substr(start, end - start));
        }
        start = end;
    }
    if (tokens.empty()) {
        return false;
    }
    if (!valid_command(tokens[0])) {
        throw EngineError(Status::Syntax);
    }
    parsed.command = tokens[0];
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string& token = tokens[index];
        size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 || token.find('=', equals + 1) != string::npos) {
            throw EngineError(Status::Syntax);
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        if (value.empty() || !valid_key(key) || parsed.args.count(key) > 0) {
            throw EngineError(Status::Syntax);
        }
        parsed.args[key] = value;
    }
    return true;
}

i64 engine::decode_int(const string& raw, i64 low, i64 high) {
    if (raw.empty()) {
        throw EngineError(Status::Value);
    }
    const char* begin = raw.data();
    const char* end = begin + raw.size();
    if (*begin == '+') {
        throw EngineError(Status::Value);
    }
    i64 value = 0;
    auto result = from_chars(begin, end, value);
    if (result.ptr != end) {
        throw EngineError(Status::Value);
    }
    if (result.ec == errc::result_out_of_range) {
        throw EngineError(Status::Range);
    }
    if (result.ec != errc{}) {
        throw EngineError(Status::Value);
    }
    if (value < low || value > high) {
        throw EngineError(Status::Range);
    }
    return value;
}

string engine::decode_text(const string& raw, int low, int high) {
    const int length = static_cast<int>(raw.size());
    if (length < low || length > high) {
        throw EngineError(Status::Value);
    }
    for (char ch : raw) {
        if (!(is_ascii_letter(ch) || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-')) {
            throw EngineError(Status::Value);
        }
    }
    return raw;
}

vector<string> engine::require_keys(
    const Parsed& parsed, const vector<string>& names) {
    if (parsed.args.size() != names.size()) {
        throw EngineError(Status::BadArg);
    }
    vector<string> values;
    values.reserve(names.size());
    for (const string& name : names) {
        auto found = parsed.args.find(name);
        if (found == parsed.args.end()) {
            throw EngineError(Status::BadArg);
        }
        values.push_back(found->second);
    }
    return values;
}

void engine::allow_keys(const Parsed& parsed, const vector<string>& names) {
    for (const auto& item : parsed.args) {
        if (find(names.begin(), names.end(), item.first) == names.end()) {
            throw EngineError(Status::BadArg);
        }
    }
}

i64 engine::optional_int(
    const Parsed& parsed, const string& name, i64 low, i64 high, i64 fallback) {
    auto found = parsed.args.find(name);
    if (found == parsed.args.end()) {
        return fallback;
    }
    return decode_int(found->second, low, high);
}
