#include "common.hpp"
using namespace std;
using namespace engine;

static bool digits_only(const string &text) {
    if (text.empty()) return false;
    for (char c : text) if (!isdigit(static_cast<unsigned char>(c))) return false;
    return true;
}

vector<string> engine::tokenize(const string &line) {
    istringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) parts.push_back(token);
    return parts;
}

Lexed engine::decode_fields(const vector<string> &tokens) {
    if (tokens.empty()) throw InputError("SYNTAX");
    Lexed result;
    result.command = tokens[0];
    for (char &c : result.command) c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    for (size_t index = 1; index < tokens.size(); ++index) {
        size_t at = tokens[index].find('=');
        if (at == 0 || at == string::npos || at + 1 == tokens[index].size()) throw InputError("SYNTAX");
        string key = tokens[index].substr(0, at);
        for (char &c : key) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
        if (result.fields.count(key)) throw InputError("SYNTAX");
        result.fields[key] = tokens[index].substr(at + 1);
    }
    return result;
}

i64 engine::decode_int(const string &value, i64 low, i64 high) {
    if (!digits_only(value)) throw InputError("ARG");
    i64 number = 0;
    for (char c : value) {
        if (number > (1000000000LL - (c - '0')) / 10) throw InputError("BOUNDS");
        number = number * 10 + (c - '0');
    }
    if (number < low || number > high) throw InputError("BOUNDS");
    return number;
}

vector<string> engine::require_all(const map<string, string> &fields, const vector<string> &names) {
    if (fields.size() != names.size()) throw InputError("ARG");
    vector<string> values;
    for (const string &name : names) {
        auto found = fields.find(name);
        if (found == fields.end()) throw InputError("ARG");
        values.push_back(found->second);
    }
    return values;
}

void engine::optional_fields(const map<string, string> &fields, const vector<string> &names) {
    for (const auto &entry : fields) {
        if (find(names.begin(), names.end(), entry.first) == names.end()) throw InputError("ARG");
    }
}
