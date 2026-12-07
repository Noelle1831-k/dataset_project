#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct Outcome {
    vector<string> lines;
    bool stop = false;
};

const char *codeName(Status status) {
    switch (status) {
    case Status::BadArg:
        return "ARG";
    case Status::NotFound:
        return "NOTFOUND";
    case Status::Empty:
        return "EMPTY";
    case Status::Exists:
        return "EXISTS";
    case Status::Full:
        return "FULL";
    case Status::Syntax:
        return "SYNTAX";
    case Status::Range:
        return "RANGE";
    case Status::Command:
        return "COMMAND";
    case Status::Ok:
        break;
    }
    return "ARG";
}

Outcome failure(Status status) {
    return Outcome{{string("ERR ") + codeName(status)}, false};
}

Outcome success(const string &line) {
    return Outcome{{line}, false};
}

bool hasExactKeys(const map<string, string> &pairs,
                  initializer_list<const char *> expected) {
    if (pairs.size() != expected.size()) {
        return false;
    }
    for (const char *key : expected) {
        if (pairs.find(key) == pairs.end()) {
            return false;
        }
    }
    return true;
}

Status parsePairs(const vector<string> &tokens, map<string, string> &pairs) {
    for (size_t index = 1; index < tokens.size(); ++index) {
        string key;
        string value;
        if (!splitPair(tokens[index], key, value)) {
            return Status::Syntax;
        }
        if (pairs.find(key) != pairs.end()) {
            return Status::BadArg;
        }
        pairs[key] = value;
    }
    return Status::Ok;
}

Status readNumber(const map<string, string> &pairs, const string &key,
                  i64 &value) {
    const auto found = pairs.find(key);
    if (found == pairs.end()) {
        return Status::BadArg;
    }
    i64 parsed = 0;
    if (!decodeInt(found->second, parsed)) {
        return Status::BadArg;
    }
    if (parsed < 0 || parsed > MAX_FIELD) {
        return Status::Range;
    }
    value = parsed;
    return Status::Ok;
}

Outcome handleRegister(OperationEngine &engine, const vector<string> &tokens) {
    map<string, string> pairs;
    const Status parsed = parsePairs(tokens, pairs);
    if (parsed != Status::Ok) {
        return failure(parsed);
    }
    if (!hasExactKeys(pairs, {"id", "lang", "loc", "comments", "blanks", "deps"})) {
        return failure(Status::BadArg);
    }
    const string &id = pairs["id"];
    string lang;
    if (!validId(id) || !normalizeLang(pairs["lang"], lang)) {
        return failure(Status::BadArg);
    }
    i64 loc = 0;
    i64 comments = 0;
    i64 blanks = 0;
    i64 deps = 0;
    Status status = readNumber(pairs, "loc", loc);
    if (status == Status::Ok) status = readNumber(pairs, "comments", comments);
    if (status == Status::Ok) status = readNumber(pairs, "blanks", blanks);
    if (status == Status::Ok) status = readNumber(pairs, "deps", deps);
    if (status != Status::Ok) {
        return failure(status);
    }
    Module module;
    if (!makeModule(id, lang, loc, comments, blanks, deps, module)) {
        return failure(Status::BadArg);
    }
    string line;
    status = engine.registerModule(module, line);
    return status == Status::Ok ? success(line) : failure(status);
}

Outcome handleUpdate(OperationEngine &engine, const vector<string> &tokens) {
    map<string, string> pairs;
    const Status parsed = parsePairs(tokens, pairs);
    if (parsed != Status::Ok) {
        return failure(parsed);
    }
    if (!hasExactKeys(pairs, {"id", "field", "value"})) {
        return failure(Status::BadArg);
    }
    const string &field = pairs["field"];
    if (!validId(pairs["id"]) ||
        (field != "loc" && field != "comments" &&
         field != "blanks" && field != "deps")) {
        return failure(Status::BadArg);
    }
    i64 value = 0;
    Status status = readNumber(pairs, "value", value);
    if (status != Status::Ok) {
        return failure(status);
    }
    string line;
    status = engine.updateModule(pairs["id"], field, value, line);
    return status == Status::Ok ? success(line) : failure(status);
}

Outcome handleRemove(OperationEngine &engine, const vector<string> &tokens) {
    map<string, string> pairs;
    const Status parsed = parsePairs(tokens, pairs);
    if (parsed != Status::Ok) {
        return failure(parsed);
    }
    if (!hasExactKeys(pairs, {"id"}) || !validId(pairs["id"])) {
        return failure(Status::BadArg);
    }
    string line;
    const Status status = engine.removeModule(pairs["id"], line);
    return status == Status::Ok ? success(line) : failure(status);
}

Outcome handleRollback(OperationEngine &engine, const vector<string> &tokens) {
    map<string, string> pairs;
    const Status parsed = parsePairs(tokens, pairs);
    if (parsed != Status::Ok) {
        return failure(parsed);
    }
    if (!hasExactKeys(pairs, {"steps"})) {
        return failure(Status::BadArg);
    }
    i64 steps = 0;
    if (!decodeBounded(pairs["steps"], 1, 1000, steps)) {
        i64 raw = 0;
        return failure(decodeInt(pairs["steps"], raw) ? Status::Range : Status::BadArg);
    }
    string line;
    const Status status = engine.rollback(static_cast<size_t>(steps), line);
    return status == Status::Ok ? success(line) : failure(status);
}

Outcome handleFilter(OperationEngine &engine, const vector<string> &tokens) {
    map<string, string> pairs;
    const Status parsed = parsePairs(tokens, pairs);
    if (parsed != Status::Ok) {
        return failure(parsed);
    }
    Query query;
    query.lang = "ANY";
    if (pairs.find("lang") != pairs.end()) {
        string lang = pairs["lang"];
        for (char &ch : lang) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        if (lang != "ANY" && !normalizeLang(lang, query.lang)) {
            return failure(Status::BadArg);
        }
        query.lang = lang;
    }
    Status status = Status::Ok;
    if (pairs.find("min_loc") != pairs.end()) status = readNumber(pairs, "min_loc", query.min_loc);
    if (status == Status::Ok && pairs.find("max_loc") != pairs.end()) status = readNumber(pairs, "max_loc", query.max_loc);
    if (status == Status::Ok && pairs.find("limit") != pairs.end()) status = readNumber(pairs, "limit", query.limit);
    if (status != Status::Ok) return failure(status);
    if (query.min_loc > query.max_loc || query.limit > 50) {
        return failure(Status::Range);
    }
    if (pairs.find("sort") != pairs.end() && !parseSortKey(pairs["sort"], query.sort)) {
        return failure(Status::BadArg);
    }
    if (pairs.find("order") != pairs.end() && !parseDescending(pairs["order"], query.descending)) {
        return failure(Status::BadArg);
    }
    const vector<Module> modules = engine.registry().list();
    vector<Module> shown;
    const size_t matched = selectModules(modules, query, shown);
    vector<string> lines;
    lines.push_back("RESULT count=" + to_string(matched) +
                    " shown=" + to_string(shown.size()));
    for (const Module &module : shown) {
        lines.push_back(formatRow(module));
    }
    return Outcome{lines, false};
}

Outcome handleReport(OperationEngine &engine, const vector<string> &tokens) {
    if (tokens.size() != 1) return failure(Status::BadArg);
    return Outcome{reportLines(engine.registry().list()), false};
}

Outcome route(OperationEngine &engine, const string &line) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) return Outcome{};
    string command = tokens[0];
    for (char &ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    if (command == "EXIT" || command == "QUIT") {
        if (tokens.size() != 1) return failure(Status::BadArg);
        return Outcome{{}, true};
    }
    if (command == "REGISTER") return handleRegister(engine, tokens);
    if (command == "UPDATE") return handleUpdate(engine, tokens);
    if (command == "REMOVE") return handleRemove(engine, tokens);
    if (command == "ROLLBACK") return handleRollback(engine, tokens);
    if (command == "FILTER") return handleFilter(engine, tokens);
    if (command == "REPORT") return handleReport(engine, tokens);
    return failure(Status::Command);
}
} // namespace

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r") == string::npos) continue;
        const Outcome outcome = route(engine, line);
        for (const string &output : outcome.lines) cout << output << '\n';
        if (outcome.stop) break;
    }
    return 0;
}
