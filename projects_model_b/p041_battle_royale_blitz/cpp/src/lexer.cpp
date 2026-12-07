#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool validCommand(const string &text) {
    if (text.empty() || !isupper(static_cast<unsigned char>(text[0]))) return false;
    for (char ch : text) {
        unsigned char value = static_cast<unsigned char>(ch);
        if (!(isupper(value) || isdigit(value) || ch == '_')) return false;
    }
    return true;
}

bool validKey(const string &key) {
    if (key.empty() || !islower(static_cast<unsigned char>(key[0]))) return false;
    for (char ch : key) {
        unsigned char value = static_cast<unsigned char>(ch);
        if (!(islower(value) || isdigit(value) || ch == '_')) return false;
    }
    return true;
}

bool validInteger(const string &raw) {
    size_t index = 0;
    if (index < raw.size() && (raw[index] == '+' || raw[index] == '-')) ++index;
    if (index == raw.size() || raw.size() - index > 10) return false;
    for (; index < raw.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(raw[index]))) return false;
    }
    return true;
}

const set<string> &commands() {
    static const set<string> values = {
        "INIT", "REGISTER", "ACT", "ZONE", "ROLLBACK", "QUERY", "EXIT", "QUIT"
    };
    return values;
}

} // namespace

lex::Parsed lex::parseLine(const string &raw) {
    Parsed result;
    size_t begin = raw.find_first_not_of(" \t\r\n");
    if (begin == string::npos) {
        result.blank = true;
        return result;
    }
    result.blank = false;
    size_t end = raw.find_last_not_of(" \t\r\n");
    string text = raw.substr(begin, end - begin + 1);
    istringstream stream(text);
    string token;
    if (!(stream >> token)) return result;
    for (char &ch : token) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    if (!validCommand(token) || commands().count(token) == 0) {
        throw ProtocolError("SYNTAX");
    }
    result.command = token;
    while (stream >> token) {
        size_t equals = token.find('=');
        if (equals == string::npos || token.find('=', equals + 1) != string::npos ||
            equals == 0 || equals + 1 == token.size()) {
            throw ProtocolError("SYNTAX");
        }
        string key = token.substr(0, equals);
        string value = token.substr(equals + 1);
        if (!validKey(key)) throw ProtocolError("SYNTAX");
        if (!result.args.emplace(key, value).second) throw ProtocolError("SYNTAX");
    }
    return result;
}

bool lex::hasArg(const Args &args, const string &key) {
    return args.find(key) != args.end();
}

i64 lex::decodeInt(const Args &args, const string &key, bool required, i64 fallback) {
    auto found = args.find(key);
    if (found == args.end()) {
        if (required) throw ProtocolError("ARG");
        return fallback;
    }
    if (!validInteger(found->second)) throw ProtocolError("ARG");
    try {
        i64 value = stoll(found->second);
        if (value < INT32_MIN || value > INT32_MAX) throw ProtocolError("ARG");
        return value;
    } catch (const exception &) {
        throw ProtocolError("ARG");
    }
}

string lex::decodeText(const Args &args, const string &key, bool required,
                       const string &fallback) {
    auto found = args.find(key);
    if (found == args.end()) {
        if (required) throw ProtocolError("ARG");
        return fallback;
    }
    if (found->second.empty() || found->second[0] == '-') throw ProtocolError("ARG");
    return found->second;
}

void lex::ensureArgs(const Args &args, const vector<string> &allowed) {
    for (const auto &entry : args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw ProtocolError("SYNTAX");
        }
    }
}
