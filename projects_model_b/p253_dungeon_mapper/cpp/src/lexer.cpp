#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string trim_copy(const string &text) {
    size_t begin = 0;
    while (begin < text.size() && isspace(static_cast<unsigned char>(text[begin]))) {
        ++begin;
    }
    size_t end = text.size();
    while (end > begin && isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }
    return text.substr(begin, end - begin);
}

bool command_spec(const string &command, vector<string> &required,
                  vector<string> &optional) {
    if (command == "INIT") {
        required = {"width", "height", "budget"};
        optional = {};
    } else if (command == "PLACE") {
        required = {"id", "kind", "x", "y", "value", "risk"};
        optional = {};
    } else if (command == "LINK") {
        required = {"from", "to"};
        optional = {};
    } else if (command == "REMOVE") {
        required = {"id"};
        optional = {};
    } else if (command == "QUERY") {
        required = {};
        optional = {"kind", "min_value", "max_risk", "sort", "top"};
    } else if (command == "REPORT") {
        required = {};
        optional = {};
    } else if (command == "ROLLBACK") {
        required = {};
        optional = {"steps"};
    } else if (command == "EXIT" || command == "QUIT") {
        required = {};
        optional = {};
    } else {
        return false;
    }
    return true;
}
}  // namespace

namespace engine {

Tokenized parse_command(const string &line) {
    Tokenized result;
    const string text = trim_copy(line);
    if (text.empty() || text[0] == '#') {
        result.blank = true;
        return result;
    }
    istringstream stream(text);
    string token;
    stream >> result.command;
    transform(result.command.begin(), result.command.end(),
              result.command.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    while (stream >> token) {
        const size_t first = token.find('=');
        const size_t last = token.rfind('=');
        if (first == string::npos || first != last || first == 0 ||
            first + 1 >= token.size()) {
            throw LexError("SYNTAX", "");
        }
        const string key = token.substr(0, first);
        const string value = token.substr(first + 1);
        if (result.fields.count(key) != 0) {
            throw LexError("SYNTAX", "");
        }
        result.fields[key] = value;
    }
    vector<string> required;
    vector<string> optional;
    if (!command_spec(result.command, required, optional)) {
        throw LexError("UNKNOWN", result.command);
    }
    for (const auto &entry : result.fields) {
        if (find(optional.begin(), optional.end(), entry.first) == optional.end() &&
            find(required.begin(), required.end(), entry.first) == required.end()) {
            throw LexError("ARG", entry.first);
        }
    }
    for (const string &key : required) {
        if (result.fields.count(key) == 0) {
            throw LexError("ARG", key);
        }
    }
    for (const string &key : {"id", "from", "to"}) {
        auto found = result.fields.find(key);
        if (found != result.fields.end() && !is_id(found->second)) {
            throw LexError("ARG", key);
        }
    }
    return result;
}

bool is_id(const string &text) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    const unsigned char first = static_cast<unsigned char>(text[0]);
    if (!isalpha(first)) {
        return false;
    }
    for (char ch : text) {
        const unsigned char code = static_cast<unsigned char>(ch);
        if (!isalnum(code) && code != '_') {
            return false;
        }
    }
    return true;
}

string require_id(const FieldMap &fields, const string &key) {
    auto found = fields.find(key);
    if (found == fields.end() || !is_id(found->second)) {
        throw LexError("ARG", key);
    }
    return found->second;
}

int decode_uint(const string &text, const string &field, int low, int high) {
    if (text.empty()) {
        throw LexError("ARG", field);
    }
    for (char ch : text) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            throw LexError("ARG", field);
        }
    }
    try {
        const long long value = stoll(text);
        if (value < low || value > high || value > 1000000000LL) {
            throw LexError("ARG", field);
        }
        return static_cast<int>(value);
    } catch (const invalid_argument &) {
        throw LexError("ARG", field);
    } catch (const out_of_range &) {
        throw LexError("ARG", field);
    }
}
}  // namespace engine
