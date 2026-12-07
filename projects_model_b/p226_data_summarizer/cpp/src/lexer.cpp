#include "common.hpp"
namespace engine {
using namespace std;

namespace {
const set<string> kCommands = {
    "ADD", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "SUMMARY", "LEADERBOARD"
};
}

Lexed split_line(const string& raw) {
    Lexed result;
    string text = raw;
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        result.blank = true;
        return result;
    }
    const auto last = text.find_last_not_of(" \t\r\n");
    text = text.substr(first, last - first + 1);
    istringstream stream(text);
    vector<string> parts;
    string token;
    while (stream >> token) parts.push_back(token);
    string word = parts[0];
    transform(word.begin(), word.end(), word.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    result.command.cmd = word;
    result.command.args.assign(parts.begin() + 1, parts.end());
    if (word == "EXIT" || word == "QUIT") {
        result.exit = true;
        result.command.cmd = "EXIT";
    } else if (!kCommands.count(word)) {
        throw ProtocolError{Status::UnknownCommand};
    } else if (result.command.args.size() > 8) {
        throw ProtocolError{Status::Syntax};
    }
    return result;
}

i64 parse_integer(const string& text, i64 low, i64 high, Status status) {
    if (text.empty() || text.size() > 12) throw ProtocolError{status};
    i64 value = 0;
    for (const char ch : text) {
        if (ch < '0' || ch > '9') throw ProtocolError{status};
        value = value * 10 + (ch - '0');
    }
    if (value < low || value > high) throw ProtocolError{status};
    return value;
}

map<string, string> parse_options(const vector<string>& args,
                                  const set<string>& allowed) {
    map<string, string> options;
    for (const string& arg : args) {
        const auto at = arg.find('=');
        if (at == string::npos || at != arg.rfind('=') ||
            at == 0 || at + 1 == arg.size()) {
            throw ProtocolError{at == string::npos || at != arg.rfind('=')
                                    ? Status::Syntax : Status::BadArg};
        }
        const string key = arg.substr(0, at);
        const string value = arg.substr(at + 1);
        if (!allowed.count(key) || options.count(key)) throw ProtocolError{Status::BadArg};
        options[key] = value;
    }
    return options;
}
}  // namespace engine
