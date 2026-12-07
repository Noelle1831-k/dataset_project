#include "common.hpp"

using namespace std;
using namespace engine;

static string joinLines(const vector<string> &lines) {
    string text;
    for (size_t index = 0; index < lines.size(); index += 1) {
        if (index > 0) text += "\n";
        text += lines[index];
    }
    return text;
}

string engine::handleLine(OperationEngine &engine, const string &line, bool &stop) {
    stop = false;
    if (isComment(line)) return "";
    vector<string> tokens;
    Status code = tokenize(line, tokens);
    if (code != Status::Ok) return string("ERR ") + statusCode(code);
    const string command = tokens[0];
    if (command == "EXIT" || command == "QUIT") {
        stop = true;
        return "";
    }
    vector<string> rest(tokens.begin() + 1, tokens.end());
    Pairs pairs;
    code = collectPairs(rest, pairs);
    if (code != Status::Ok) return string("ERR ") + statusCode(code);
    string lineOut;
    vector<string> lines;
    if (command == "REGISTER") {
        code = engine.registerEntry(pairs, lineOut);
    } else if (command == "UPDATE") {
        code = engine.updateEntry(pairs, lineOut);
    } else if (command == "REMOVE") {
        code = engine.removeEntry(pairs, lineOut);
    } else if (command == "ROLLBACK") {
        code = engine.rollback(pairs, lineOut);
    } else if (command == "FILTER") {
        code = applyFilter(engine.registry(), pairs, lines);
    } else if (command == "LEADERBOARD") {
        code = leaderboard(engine.registry(), pairs, lines);
    } else if (command == "REPORT") {
        ReportArgs args;
        code = parseReport(pairs, args);
        if (code == Status::Ok) lines = renderReport(project(engine.registry(), args));
    } else {
        code = Status::Cmd;
    }
    if (code != Status::Ok) return string("ERR ") + statusCode(code);
    return lines.empty() ? lineOut : joinLines(lines);
}

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        if (!raw.empty() && raw.back() == '\r') raw.pop_back();
        bool stop = false;
        string produced = handleLine(engine, raw, stop);
        if (!produced.empty()) cout << produced << "\n";
        if (stop) break;
    }
    return 0;
}
