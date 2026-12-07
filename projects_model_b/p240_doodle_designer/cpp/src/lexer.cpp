#include "common.hpp"

using namespace std;
using namespace engine;

static bool valid_key(const string &key) {
    if (key.empty() || key.size() > 12) return false;
    for (char ch : key) {
        if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || ch == '_')) return false;
    }
    return true;
}

bool engine::parse_line(const string &line, ParsedLine &out) {
    istringstream stream(line);
    vector<string> tokens;
    string token;
    while (stream >> token) tokens.push_back(token);
    if (tokens.empty()) return false;
    out.command = tokens[0];
    for (char &ch : out.command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    out.fields.clear();
    for (size_t index = 1; index < tokens.size(); index += 1) {
        const string &item = tokens[index];
        size_t equals = item.find('=');
        if (equals == string::npos || equals == 0 || equals != item.rfind('=')) {
            throw EngineError("SYNTAX");
        }
        string key = item.substr(0, equals);
        string value = item.substr(equals + 1);
        if (!valid_key(key) || value.empty() || out.fields.count(key) > 0 || out.fields.size() >= 16) {
            throw EngineError("SYNTAX");
        }
        out.fields.emplace(key, value);
    }
    return true;
}

void engine::require_fields(const map<string, string> &fields, const vector<string> &keys) {
    for (const string &key : keys) {
        if (fields.find(key) == fields.end()) throw EngineError("ARG");
    }
}

i64 engine::int_field(const map<string, string> &fields, const string &key, i64 low, i64 high) {
    auto found = fields.find(key);
    if (found == fields.end()) throw EngineError("ARG");
    string raw = found->second;
    if (!raw.empty() && raw[0] == '+') raw.erase(raw.begin());
    if (raw.empty() || raw.size() > 9) throw EngineError("ARG");
    for (char ch : raw) {
        if (ch < '0' || ch > '9') throw EngineError("ARG");
    }
    i64 value = static_cast<i64>(stoll(raw));
    if (value < low || value > high) throw EngineError("ARG");
    return value;
}

string engine::text_field(const map<string, string> &fields, const string &key) {
    auto found = fields.find(key);
    if (found == fields.end() || found->second.empty()) throw EngineError("ARG");
    return found->second;
}

void engine::reject_extra(const map<string, string> &fields, const vector<string> &allowed) {
    for (const auto &row : fields) {
        if (find(allowed.begin(), allowed.end(), row.first) == allowed.end()) {
            throw EngineError("SYNTAX");
        }
    }
}
