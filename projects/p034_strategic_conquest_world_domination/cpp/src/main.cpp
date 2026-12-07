#include "app.hpp"

using namespace std;

static vector<string> emit_mutation(Game &game, History &history, const string &command,
                                    const vector<string> &tokens) {
    history_push(history, game);
    if (command == "MARCH") {
        if (!arg_count(tokens, 4)) {
            history_discard(history);
            return {"ERR ARG_COUNT"};
        }
        int sourceId;
        int targetId;
        int sent;
        if (!parse_int(tokens[1], sourceId) || !parse_int(tokens[2], targetId) || !parse_int(tokens[3], sent)) {
            history_discard(history);
            return {"ERR ARG_TYPE"};
        }
        MarchResult payload;
        string error = do_march(game, sourceId, targetId, sent, payload);
        if (!error.empty()) {
            history_discard(history);
            return {error};
        }
        return {march_text("OK MARCH", payload)};
    }
    if (command == "RECRUIT") {
        if (!arg_count(tokens, 3)) {
            history_discard(history);
            return {"ERR ARG_COUNT"};
        }
        int territoryId;
        int amount;
        if (!parse_int(tokens[1], territoryId) || !parse_int(tokens[2], amount)) {
            history_discard(history);
            return {"ERR ARG_TYPE"};
        }
        int newTroops = 0;
        int gold = 0;
        string error = do_recruit(game, territoryId, amount, newTroops, gold);
        if (!error.empty()) {
            history_discard(history);
            return {error};
        }
        return {"OK RECRUIT territory=" + to_string(territoryId) + " troops=" + to_string(newTroops) +
                " gold=" + to_string(gold)};
    }
    if (command == "FORTIFY") {
        if (!arg_count(tokens, 3)) {
            history_discard(history);
            return {"ERR ARG_COUNT"};
        }
        int territoryId;
        int points;
        if (!parse_int(tokens[1], territoryId) || !parse_int(tokens[2], points)) {
            history_discard(history);
            return {"ERR ARG_TYPE"};
        }
        int newDefense = 0;
        int gold = 0;
        string error = do_fortify(game, territoryId, points, newDefense, gold);
        if (!error.empty()) {
            history_discard(history);
            return {error};
        }
        return {"OK FORTIFY territory=" + to_string(territoryId) + " defense=" + to_string(newDefense) +
                " gold=" + to_string(gold)};
    }
    history_discard(history);
    return {"ERR UNKNOWN_COMMAND"};
}

static vector<string> report_command(Game &game, const vector<string> &tokens) {
    if (tokens.size() < 2) {
        return {"ERR ARG_COUNT"};
    }
    const string &kind = tokens[1];
    if (kind == "STATE") {
        if (tokens.size() > 3) {
            return {"ERR ARG_COUNT"};
        }
        string owner = tokens.size() == 3 ? tokens[2] : "";
        if (!owner.empty() && !owner_exists(owner)) {
            return {"ERR UNKNOWN_OWNER"};
        }
        vector<string> lines;
        report_state(game, owner, lines);
        return lines;
    }
    if (kind == "EVAL") {
        if (tokens.size() > 3) {
            return {"ERR ARG_COUNT"};
        }
        string owner = tokens.size() == 3 ? tokens[2] : "P1";
        if (!owner_exists(owner)) {
            return {"ERR UNKNOWN_OWNER"};
        }
        return {evaluation_line(game, owner)};
    }
    if (kind == "STATS") {
        return arg_count(tokens, 2) ? vector<string>{global_stats(game)} : vector<string>{"ERR ARG_COUNT"};
    }
    if (kind == "TERRITORY" || kind == "ADJACENT") {
        if (!arg_count(tokens, 3)) {
            return {"ERR ARG_COUNT"};
        }
        int regionId;
        if (!parse_int(tokens[2], regionId)) {
            return {"ERR ARG_TYPE"};
        }
        vector<string> lines;
        bool ok = kind == "TERRITORY" ? report_territory(game, regionId, lines) : report_adjacent(game, regionId, lines);
        return ok ? lines : vector<string>{"ERR UNKNOWN_TERRITORY"};
    }
    if (kind == "OWNER") {
        if (!arg_count(tokens, 3)) {
            return {"ERR ARG_COUNT"};
        }
        if (!owner_exists(tokens[2])) {
            return {"ERR UNKNOWN_OWNER"};
        }
        vector<string> lines;
        bool ok = report_owner(game, tokens[2], lines);
        return ok ? lines : vector<string>{"ERR UNKNOWN_OWNER"};
    }
    if (kind == "PATH") {
        if (!arg_count(tokens, 4)) {
            return {"ERR ARG_COUNT"};
        }
        int startId;
        int endId;
        if (!parse_int(tokens[2], startId) || !parse_int(tokens[3], endId)) {
            return {"ERR ARG_TYPE"};
        }
        string line = report_path(game, startId, endId);
        return line.empty() ? vector<string>{"ERR UNKNOWN_TERRITORY"} : vector<string>{line};
    }
    if (kind == "RANK") {
        if (tokens.size() > 3) {
            return {"ERR ARG_COUNT"};
        }
        int limit = 3;
        if (tokens.size() == 3 && !valid_limit(tokens[2], 1, 3, limit)) {
            return {"ERR RANGE"};
        }
        return ranking_lines(game, limit);
    }
    return {"ERR UNKNOWN_REPORT"};
}

static void dispatch(const vector<string> &tokens, Game &game, bool &initialized, History &history,
                     vector<string> &out, bool &done) {
    out.clear();
    done = false;
    if (tokens.empty()) {
        return;
    }
    const string &command = tokens[0];
    if (command == "QUIT") {
        if (!arg_count(tokens, 1)) {
            out.push_back("ERR ARG_COUNT");
        } else {
            out.push_back("OK QUIT");
            done = true;
        }
        return;
    }
    if (command == "INIT") {
        if (!arg_count(tokens, 2)) {
            out.push_back("ERR ARG_COUNT");
            return;
        }
        int scenario;
        if (!parse_int(tokens[1], scenario)) {
            out.push_back("ERR ARG_TYPE");
            return;
        }
        if (scenario < 1 || scenario > 3) {
            out.push_back("ERR RANGE");
            return;
        }
        game = new_game(scenario);
        initialized = true;
        history_clear(history);
        out.push_back("OK INIT scenario=" + to_string(scenario) + " turn=1 max_turns=20 territories=7");
        return;
    }
    if (!initialized) {
        out.push_back("ERR NO_INIT");
        return;
    }
    if (command == "MARCH" || command == "RECRUIT" || command == "FORTIFY") {
        out = emit_mutation(game, history, command, tokens);
        return;
    }
    if (command == "STEP") {
        if (!arg_count(tokens, 1)) {
            out.push_back("ERR ARG_COUNT");
            return;
        }
        history_push(history, game);
        int gained = 0;
        vector<string> aiLines;
        string error = do_step(game, gained, aiLines);
        if (!error.empty()) {
            history_discard(history);
            out.push_back(error);
            return;
        }
        out.push_back("OK STEP turn=" + to_string(game.turn) + " income=" + to_string(gained) +
                      " ai_actions=" + to_string(aiLines.size()));
        for (const string &line : aiLines) {
            out.push_back(line);
        }
        return;
    }
    if (command == "UNDO") {
        if (!arg_count(tokens, 1)) {
            out.push_back("ERR ARG_COUNT");
            return;
        }
        Game restored;
        if (!history_undo(history, restored)) {
            out.push_back("ERR HISTORY_EMPTY");
            return;
        }
        game = restored;
        out.push_back("OK UNDO turn=" + to_string(game.turn) + " gold=" +
                      to_string(get_faction(game, "P1")->gold));
        return;
    }
    if (command == "REPORT") {
        out = report_command(game, tokens);
        return;
    }
    out.push_back("ERR UNKNOWN_COMMAND");
}

int main(void) {
    Game game{};
    bool initialized = false;
    History history = new_history();
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        vector<string> out;
        bool done = false;
        dispatch(tokens, game, initialized, history, out, done);
        for (const string &line : out) {
            cout << line << '\n';
        }
        if (done) {
            break;
        }
    }
    return 0;
}
