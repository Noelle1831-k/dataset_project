#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const set<string> &allowed_fields(const string &command) {
    static const set<string> register_fields = {
        "id", "title", "category", "level", "minutes", "rating", "format"};
    static const set<string> remove_fields = {"id"};
    static const set<string> rollback_fields = {"steps"};
    static const set<string> filter_fields = {
        "id", "category", "level", "max_minutes", "min_rating", "format"};
    static const set<string> leaderboard_fields = {"top", "category"};
    static const set<string> empty_fields = {};
    if (command == "REGISTER" || command == "UPDATE") return register_fields;
    if (command == "REMOVE") return remove_fields;
    if (command == "ROLLBACK") return rollback_fields;
    if (command == "FILTER") return filter_fields;
    if (command == "LEADERBOARD") return leaderboard_fields;
    return empty_fields;
}

bool known_command(const string &command) {
    static const set<string> commands = {
        "REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
        "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT"};
    return commands.count(command) > 0;
}

string upper_copy(const string &text) {
    string result = text;
    for (char &value : result) {
        value = static_cast<char>(toupper(static_cast<unsigned char>(value)));
    }
    return result;
}

}  // namespace

string engine::status_code(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "ARG";
        case Status::Conflict: return "CONFLICT";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        default: return "SYNTAX";
    }
}

Command engine::tokenize_line(const string &line) {
    istringstream stream(line);
    vector<string> words;
    string word;
    while (stream >> word) words.push_back(word);
    if (words.empty()) throw ProtocolError(Status::Syntax);
    const string command = upper_copy(words[0]);
    if (!known_command(command)) throw ProtocolError(Status::Syntax);
    const set<string> &allowed = allowed_fields(command);
    Fields fields;
    for (size_t index = 1; index < words.size(); ++index) {
        const string &token = words[index];
        const size_t split = token.find('=');
        if (split == string::npos || split == 0 || split + 1 >= token.size()
            || token.find('=', split + 1) != string::npos) {
            throw ProtocolError(Status::Syntax);
        }
        const string key = token.substr(0, split);
        const string value = token.substr(split + 1);
        if (fields.count(key) > 0) throw ProtocolError(Status::Syntax);
        if (allowed.count(key) == 0) throw ProtocolError(Status::BadArg);
        fields.emplace(key, value);
    }
    return Command{command, fields};
}

bool engine::has_field(const Fields &fields, const string &key) {
    return fields.find(key) != fields.end();
}

optional<int> engine::parse_integer(const Fields &fields, const string &key,
                                    int low, int high, bool required) {
    auto found = fields.find(key);
    if (found == fields.end()) {
        if (required) throw ProtocolError(Status::BadArg);
        return nullopt;
    }
    const string &raw = found->second;
    if (raw.empty()) throw ProtocolError(Status::BadArg);
    i64 value = 0;
    for (char character : raw) {
        if (character < '0' || character > '9') throw ProtocolError(Status::BadArg);
        value = value * 10 + (character - '0');
        if (value > static_cast<i64>(high)) throw ProtocolError(Status::BadArg);
    }
    if (value < low) throw ProtocolError(Status::BadArg);
    return static_cast<int>(value);
}

optional<string> engine::parse_name(const Fields &fields, const string &key,
                                    size_t limit, bool required) {
    auto found = fields.find(key);
    if (found == fields.end()) {
        if (required) throw ProtocolError(Status::BadArg);
        return nullopt;
    }
    const string &raw = found->second;
    if (raw.empty() || raw.size() > limit) throw ProtocolError(Status::BadArg);
    for (char character : raw) {
        const bool allowed = (character >= 'a' && character <= 'z')
            || (character >= 'A' && character <= 'Z')
            || (character >= '0' && character <= '9')
            || character == '_' || character == '-';
        if (!allowed) throw ProtocolError(Status::BadArg);
    }
    return raw;
}
