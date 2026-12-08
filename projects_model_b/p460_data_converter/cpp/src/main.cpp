#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct DispatchResult {
    vector<string> lines;
    bool stop;
};

string upperCommand(const string &text) {
    string out = text;
    for (char &ch : out) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return out;
}

DispatchResult rollback(const vector<string> &tokens, OperationEngine &engine,
                        Journal &journal) {
    i64 steps = 0;
    if (!parseIntToken(tokens[1], steps, 1, 1024)) return {{"ERR ARG"}, false};
    if (journal.empty()) return {{"ERR EMPTY"}, false};
    const int restored = journal.rollback(engine.registry_ref(), static_cast<int>(steps));
    const string line = "OK ROLLBACK steps=" + to_string(steps) + " restored="
        + to_string(restored) + " datasets=" + to_string(engine.registry_ref().count());
    return {{line}, false};
}

DispatchResult dispatch(const string &line, OperationEngine &engine, Journal &journal) {
    const vector<string> tokens = tokenize(line);
    if (tokens.empty()) return {{}, false};
    const string command = upperCommand(tokens[0]);
    if (command == "EXIT" || command == "QUIT") return {{}, true};
    string summary = "ERR SYNTAX";
    vector<string> rows;
    if (command == "DEFINE" && tokens.size() == 4) {
        summary = engine.define(tokens[1], tokens[2], tokens[3]);
    } else if (command == "APPEND" && tokens.size() == 3) {
        summary = engine.append(tokens[1], tokens[2]);
    } else if (command == "CONVERT" && tokens.size() == 5) {
        summary = engine.convert(tokens[1], tokens[2], tokens[3], tokens[4]);
    } else if (command == "ROLLBACK" && tokens.size() == 2) {
        return rollback(tokens, engine, journal);
    } else if (command == "FILTER" && tokens.size() == 5) {
        const QueryResult answer = filterRows(engine.registry_ref(), tokens[1],
                                              tokens[2], tokens[3], tokens[4]);
        summary = answer.summary;
        rows = answer.rows;
    } else if (command == "RANK" && tokens.size() == 4) {
        const QueryResult answer = rankRows(engine.registry_ref(), tokens[1],
                                            tokens[2], tokens[3]);
        summary = answer.summary;
        rows = answer.rows;
    } else if (command == "REPORT" && tokens.size() == 3) {
        summary = reportColumn(engine.registry_ref(), tokens[1], tokens[2]);
    }
    if ((command == "FILTER" || command == "RANK") && !rows.empty()) {
        rows.push_back(summary);
        return {rows, false};
    }
    return {{summary}, false};
}
}

int main() {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        const DispatchResult answer = dispatch(line, engine, journal);
        for (const string &out : answer.lines) cout << out << '\n';
        if (answer.stop) break;
    }
    return 0;
}
