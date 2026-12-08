#include "common.hpp"

#include <algorithm>
#include <cctype>

using namespace std;
using namespace engine;

namespace engine {

static bool name_char(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

static bool message_char(char ch) {
    return name_char(ch) || ch == '.' || ch == ':' || ch == '/';
}

string decode_name(const string &value, size_t limit) {
    string text = value;
    for (char &ch : text) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    const size_t start = text.find_first_not_of(" \t\r\n");
    const size_t finish = text.find_last_not_of(" \t\r\n");
    if (start == string::npos) throw ProtocolError(Status::BadArg, "ARG");
    text = text.substr(start, finish - start + 1);
    if (text.empty() || text.size() > limit) throw ProtocolError(Status::BadArg, "ARG");
    for (char ch : text) if (!name_char(ch)) throw ProtocolError(Status::BadArg, "ARG");
    return text;
}

string decode_message(const string &value) {
    string text = value;
    for (char &ch : text) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    if (text.empty() || text.size() > 40) throw ProtocolError(Status::BadArg, "ARG");
    for (char ch : text) if (!message_char(ch)) throw ProtocolError(Status::BadArg, "ARG");
    return text;
}

i64 decode_int(const string &value, i64 minimum, i64 maximum) {
    if (value.empty() || value.size() > 9) throw ProtocolError(Status::BadArg, "ARG");
    for (char ch : value) if (!isdigit(static_cast<unsigned char>(ch))) {
        throw ProtocolError(Status::BadArg, "ARG");
    }
    const i64 number = stoll(value);
    if (number < minimum || number > maximum) throw ProtocolError(Status::Range, "RANGE");
    return number;
}

bool tokenize_line(const string &line, Parsed &out) {
    istringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) parts.push_back(token);
    if (parts.empty()) return false;
    if (parts.size() > 9) throw ProtocolError(Status::Syntax, "SYNTAX");
    string command = parts[0];
    for (char &ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    static const Lines known = {"REGISTER", "UPDATE", "RESOLVE", "FILTER", "LEADERBOARD",
                                "REPORT", "ROLLBACK", "INSPECT", "EXIT", "QUIT"};
    if (find(known.begin(), known.end(), command) == known.end()) {
        throw ProtocolError(Status::Unknown, "UNKNOWN");
    }
    out = Parsed{command, Args{}};
    for (size_t index = 1; index < parts.size(); ++index) {
        const string &part = parts[index];
        if (count(part.begin(), part.end(), '=') != 1) {
            throw ProtocolError(Status::Syntax, "SYNTAX");
        }
        const size_t split = part.find('=');
        string key = part.substr(0, split);
        for (char &ch : key) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        const string value = part.substr(split + 1);
        if (key.empty() || value.empty() || out.args.count(key) != 0) {
            throw ProtocolError(Status::Syntax, "SYNTAX");
        }
        out.args[key] = value;
    }
    return true;
}

void require_keys(const Args &args, const Lines &allowed, const Lines &required) {
    for (const auto &entry : args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw ProtocolError(Status::BadArg, "ARG");
        }
    }
    for (const string &key : required) {
        if (args.count(key) == 0) throw ProtocolError(Status::BadArg, "ARG");
    }
}

}  // namespace engine
