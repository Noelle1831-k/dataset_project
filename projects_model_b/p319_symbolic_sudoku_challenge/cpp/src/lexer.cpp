#include "common.hpp"
using namespace std;
using namespace engine;

static bool digits_only(const string &text) {
    if (text.empty()) return false;
    return all_of(text.begin(), text.end(), [](char ch) { return isdigit(static_cast<unsigned char>(ch)) != 0; });
}

static int decode_int(const string &text) {
    if (!digits_only(text)) throw EngineError("ERR_ARG");
    int value = 0;
    for (char ch : text) {
        value = value * 10 + (ch - '0');
        if (value > 100000000) throw EngineError("ERR_ARG");
    }
    return value;
}

static const set<string> &allowed_for(const string &command) {
    static const set<string> init = {"DIFFICULTY"};
    static const set<string> place = {"R", "C", "V"};
    static const set<string> remove = {"R", "C"};
    static const set<string> undo = {"N"};
    static const set<string> none = {};
    if (command == "INIT") return init;
    if (command == "PLACE") return place;
    if (command == "REMOVE") return remove;
    if (command == "UNDO") return undo;
    return none;
}

Request engine::parse_request(const string &line) {
    string upper = line;
    transform(upper.begin(), upper.end(), upper.begin(), [](char ch) { return static_cast<char>(toupper(static_cast<unsigned char>(ch))); });
    istringstream stream(upper);
    vector<string> parts;
    string token;
    while (stream >> token) parts.push_back(token);
    if (parts.empty()) throw EngineError("ERR_SYNTAX");
    const string command = parts.front();
    static const set<string> commands = {"INIT", "PLACE", "REMOVE", "HINT", "UNDO", "CHECK", "STATS", "QUIT", "EXIT"};
    if (commands.count(command) == 0) throw EngineError("ERR_UNKNOWN");
    Request request;
    request.command = command;
    const set<string> &allowed = allowed_for(command);
    map<string, bool> seen;
    for (size_t i = 1; i < parts.size(); ++i) {
        size_t eq = parts[i].find('=');
        if (eq == string::npos) throw EngineError("ERR_SYNTAX");
        string key = parts[i].substr(0, eq);
        string raw = parts[i].substr(eq + 1);
        if (allowed.count(key) == 0 || seen[key] || raw.empty()) throw EngineError("ERR_SYNTAX");
        seen[key] = true;
        if (key == "DIFFICULTY") {
            if (raw != "EASY" && raw != "MEDIUM" && raw != "HARD") throw EngineError("ERR_ARG");
            request.difficulty = raw;
            request.has_difficulty = true;
        } else {
            request.numbers[key] = decode_int(raw);
        }
    }
    static const set<string> required_place = {"R", "C", "V"};
    static const set<string> required_remove = {"R", "C"};
    const set<string> *required = nullptr;
    static const set<string> required_init = {"DIFFICULTY"};
    if (command == "INIT") required = &required_init;
    if (command == "PLACE") required = &required_place;
    if (command == "REMOVE") required = &required_remove;
    if (required != nullptr) {
        for (const string &key : *required) {
            if (!seen[key]) throw EngineError("ERR_MISSING");
        }
    }
    if (command == "UNDO" && !seen["N"]) request.numbers["N"] = 1;
    return request;
}
