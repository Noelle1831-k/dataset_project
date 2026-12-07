#include "common.hpp"
using namespace std;
using namespace engine;

struct RouteResult {
    vector<string> lines;
    bool stop;
};

static vector<string> run_filter(Registry& registry, const vector<string>& tokens) {
    Fields fields;
    if (!lex_split_fields(tokens, fields)
        || !lex_require_keys(fields, {}, {"id", "min", "max"})) {
        return {"ERR BAD_ARGS"};
    }
    string sid = fields.count("id") != 0 ? fields["id"] : "";
    if (!lex_valid_token(sid, 16, "")) {
        return {"ERR BAD_VALUE"};
    }
    string lowText = fields.count("min") != 0 ? fields["min"] : "0";
    string highText = fields.count("max") != 0 ? fields["max"] : "127";
    i64 low = 0;
    i64 high = 0;
    if (!lex_bounded(lowText, 0, 127, low) || !lex_bounded(highText, 0, 127, high)
        || low > high) {
        return {"ERR BAD_VALUE"};
    }
    const Scale* scale = registry.get(sid);
    if (scale == nullptr) {
        return {"ERR NOT_FOUND id=" + sid};
    }
    vector<int> hits = srch_filter(*scale, static_cast<int>(low), static_cast<int>(high));
    return {"FILTER id=" + sid + " count=" + to_string(hits.size())
        + " pitches=" + srch_format(hits)};
}

static vector<string> run_report(Registry& registry, const vector<string>& tokens) {
    Fields fields;
    if (!lex_split_fields(tokens, fields) || !lex_require_keys(fields, {"id"}, {})) {
        return {"ERR BAD_ARGS"};
    }
    string sid = fields["id"];
    if (!lex_valid_token(sid, 16, "")) {
        return {"ERR BAD_VALUE"};
    }
    const Scale* scale = registry.get(sid);
    if (scale == nullptr) {
        return {"ERR NOT_FOUND id=" + sid};
    }
    if (scale->pitches.empty()) {
        return {"ERR EMPTY id=" + sid};
    }
    return {met_report_line(*scale)};
}

static vector<string> run_leaderboard(Registry& registry, const vector<string>& tokens) {
    Fields fields;
    if (!lex_split_fields(tokens, fields) || !lex_require_keys(fields, {}, {"limit"})) {
        return {"ERR BAD_ARGS"};
    }
    string limitText = fields.count("limit") != 0 ? fields["limit"] : "5";
    i64 limit = 0;
    if (!lex_bounded(limitText, 1, 50, limit)) {
        return {"ERR BAD_VALUE"};
    }
    return srch_leaderboard(registry.values(), static_cast<int>(limit));
}

static vector<string> run_inspect(Registry& registry, const vector<string>& tokens) {
    Fields fields;
    if (!lex_split_fields(tokens, fields) || !lex_require_keys(fields, {"id"}, {})) {
        return {"ERR BAD_ARGS"};
    }
    string sid = fields["id"];
    if (!lex_valid_token(sid, 16, "")) {
        return {"ERR BAD_VALUE"};
    }
    const Scale* scale = registry.get(sid);
    if (scale == nullptr) {
        return {"ERR NOT_FOUND id=" + sid};
    }
    return {met_inspect_line(*scale)};
}

static RouteResult dispatch(OperationEngine& engine, const string& command,
                            const vector<string>& tokens) {
    if (command == "EXIT" || command == "QUIT") {
        return {{}, true};
    }
    if (command == "DEFINE") {
        return {{engine.define(tokens)}, false};
    }
    if (command == "ADD") {
        return {{engine.add(tokens)}, false};
    }
    if (command == "REMOVE") {
        return {{engine.remove(tokens)}, false};
    }
    if (command == "ROLLBACK") {
        return {{engine.rollback(tokens)}, false};
    }
    if (command == "FILTER") {
        return {run_filter(*engine.registry, tokens), false};
    }
    if (command == "REPORT") {
        return {run_report(*engine.registry, tokens), false};
    }
    if (command == "LEADERBOARD") {
        return {run_leaderboard(*engine.registry, tokens), false};
    }
    if (command == "INSPECT") {
        return {run_inspect(*engine.registry, tokens), false};
    }
    string lowered = command;
    for (char& ch : lowered) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return {{"ERR BAD_COMMAND cmd=" + lowered}, false};
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = lex_tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        string command = tokens[0];
        for (char& ch : command) {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        }
        vector<string> rest(tokens.begin() + 1, tokens.end());
        RouteResult result = dispatch(engine, command, rest);
        for (const string& line : result.lines) {
            cout << line << '\n';
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}
