#include "common.hpp"

using namespace std;
using namespace engine;

static vector<MetricRow> build_report_rows(const Registry &registry) {
    vector<MetricRow> rows;
    string previous;
    for (const string &cid : registry.order) {
        const Chord &chord = registry.items.at(cid);
        MetricRow row;
        row.cid = cid;
        row.tension = TENSION.at(chord.quality);
        row.beats = chord.beats;
        row.score = dom_score(chord.root, chord.quality, chord.beats, previous);
        rows.push_back(row);
        previous = chord.root;
    }
    return rows;
}

DispatchResult engine::route_dispatch(const vector<string> &tokens, OperationEngine &engine) {
    string command = tokens[0];
    transform(command.begin(), command.end(), command.begin(),
              [](char value) { return static_cast<char>(value >= 'a' && value <= 'z' ? value - 32 : value); });
    if (command == "EXIT" || command == "QUIT") {
        if (tokens.size() != 1) {
            throw CommandError("ERR SYNTAX");
        }
        return {{}, true};
    }
    if (command == "DEFINE") {
        if (tokens.size() != 5) {
            throw CommandError("ERR SYNTAX");
        }
        string cid = lex_id(tokens[1]);
        string root = lex_root(tokens[2]);
        string quality = lex_quality(tokens[3]);
        int beats = lex_beats(tokens[4]);
        return {engine.define(cid, root, quality, beats), false};
    }
    if (command == "UPDATE") {
        if (tokens.size() != 4) {
            throw CommandError("ERR SYNTAX");
        }
        string cid = lex_id(tokens[1]);
        string field = tokens[2];
        transform(field.begin(), field.end(), field.begin(),
                  [](char value) { return static_cast<char>(value >= 'A' && value <= 'Z' ? value + 32 : value); });
        return {engine.update(cid, field, tokens[3]), false};
    }
    if (command == "REMOVE") {
        if (tokens.size() != 2) {
            throw CommandError("ERR SYNTAX");
        }
        return {engine.remove(lex_id(tokens[1])), false};
    }
    if (command == "ROLLBACK") {
        if (tokens.size() != 2) {
            throw CommandError("ERR SYNTAX");
        }
        int steps = static_cast<int>(lex_integer(tokens[1], 1, 1000, "ERR BAD_VALUE"));
        return {engine.rollback(steps), false};
    }
    if (command == "FILTER") {
        Filter filter = lex_filter(vector<string>(tokens.begin() + 1, tokens.end()));
        return {srch_render(engine.registry, filter), false};
    }
    if (command == "SUGGEST") {
        if (tokens.size() != 2) {
            throw CommandError("ERR SYNTAX");
        }
        return {engine.suggest(lex_id(tokens[1])), false};
    }
    if (command == "REPORT") {
        if (tokens.size() != 1) {
            throw CommandError("ERR SYNTAX");
        }
        return {met_render(met_evaluate(build_report_rows(engine.registry))), false};
    }
    throw CommandError("ERR UNKNOWN_COMMAND");
}

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lex_tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        try {
            DispatchResult result = route_dispatch(tokens, engine);
            for (const string &output : result.lines) {
                cout << output << '\n';
            }
            if (result.stop) {
                break;
            }
        } catch (const CommandError &error) {
            cout << error.code << '\n';
        } catch (...) {
            cout << "ERR SYNTAX" << '\n';
        }
    }
    return 0;
}
