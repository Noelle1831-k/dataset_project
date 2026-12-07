#include "common.hpp"
namespace engine {
using namespace std;
static bool integer_text(const string &text) {
    size_t index = (text.size() > 0 && (text[0] == '+' || text[0] == '-')) ? 1 : 0;
    if (index == text.size()) return false;
    while (index < text.size()) {
        if (!isdigit(static_cast<unsigned char>(text[index]))) return false;
        ++index;
    }
    return true;
}
optional<Command> tokenize(const string &line) {
    size_t start = line.find_first_not_of(" \t\r\n");
    if (start == string::npos) return nullopt;
    size_t finish = line.find_first_of(" \t\r\n", start);
    Command command;
    command.name = line.substr(start, finish - start);
    for (char &item : command.name) item = static_cast<char>(toupper(static_cast<unsigned char>(item)));
    size_t index = finish;
    while (index != string::npos && index < line.size()) {
        start = line.find_first_not_of(" \t\r\n", index);
        if (start == string::npos) break;
        finish = line.find_first_of(" \t\r\n", start);
        string word = line.substr(start, finish == string::npos ? string::npos : finish - start);
        size_t equal = word.find('=');
        if (equal == string::npos || equal == 0 || equal + 1 == word.size()) throw EngineError("SYNTAX");
        string key = lower_copy(word.substr(0, equal));
        if (command.args.count(key) != 0) throw EngineError("DUP_ARG");
        command.args[key] = word.substr(equal + 1);
        index = finish;
    }
    return command;
}
string lower_copy(const string &value) {
    string result = value;
    for (char &item : result) item = static_cast<char>(tolower(static_cast<unsigned char>(item)));
    return result;
}
i64 parse_int_arg(const Args &args, const string &key, optional<i64> minimum, optional<i64> maximum,
                  bool required, i64 fallback) {
    auto found = args.find(key);
    if (found == args.end()) {
        if (required) throw EngineError("MISSING_ARG");
        return fallback;
    }
    const string &text = found->second;
    if (!integer_text(text)) throw EngineError("BAD_INT");
    i64 value = 0;
    try { value = stoll(text); } catch (const exception &) { throw EngineError("BAD_INT"); }
    if ((minimum && value < *minimum) || (maximum && value > *maximum)) throw EngineError("BAD_RANGE");
    return value;
}
string parse_choice(const Args &args, const string &key, const set<string> &choices,
                    const optional<string> &fallback) {
    auto found = args.find(key);
    if (found == args.end()) {
        if (!fallback) throw EngineError("MISSING_ARG");
        return *fallback;
    }
    const string value = lower_copy(found->second);
    if (choices.count(value) == 0) throw EngineError("BAD_CHOICE");
    return value;
}
vector<string> parse_csv(const Args &args, const string &key) {
    vector<string> parts;
    auto found = args.find(key);
    if (found == args.end()) return parts;
    stringstream stream(found->second);
    string part;
    while (getline(stream, part, ',')) if (!part.empty()) parts.push_back(part);
    return parts;
}
void reject_unknown(const Args &args, const set<string> &allowed) {
    for (const auto &entry : args) if (allowed.count(entry.first) == 0) throw EngineError("UNKNOWN_ARG");
}
}
