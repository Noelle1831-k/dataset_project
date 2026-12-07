#include "common.hpp"

namespace {
using namespace std;
using namespace engine;

vector<string> handleRegister(Engine& engine, const Line& line) {
    lex::requireFields(line, {"id", "notes"}, {});
    return engine.registerTrack(lex::decodeId(lex::field(line, "id")),
                                lex::decodeNotes(lex::field(line, "notes")));
}

vector<string> handleUpdate(Engine& engine, const Line& line) {
    lex::requireFields(line, {"id", "notes"}, {});
    return engine.updateTrack(lex::decodeId(lex::field(line, "id")),
                              lex::decodeNotes(lex::field(line, "notes")));
}

vector<string> handleRemove(Engine& engine, const Line& line) {
    lex::requireFields(line, {"id"}, {});
    return engine.removeTrack(lex::decodeId(lex::field(line, "id")));
}

vector<string> handleAnalyze(Engine& engine, const Line& line) {
    lex::requireFields(line, {"id"}, {});
    return engine.analyze(lex::decodeId(lex::field(line, "id")));
}

vector<string> handleFilter(Engine& engine, const Line& line) {
    lex::requireFields(line, {}, {"mode", "key", "min_confidence"});
    bool modeSet = lex::hasField(line, "mode");
    string mode = modeSet ? lex::decodeMode(lex::field(line, "mode")) : string();
    bool tonicSet = lex::hasField(line, "key");
    int tonic = tonicSet ? lex::decodeTonic(lex::field(line, "key")) : 0;
    int threshold = lex::hasField(line, "min_confidence")
        ? static_cast<int>(lex::decodeInt(lex::field(line, "min_confidence"), 0, 10000)) : 0;
    return engine.filterTracks(modeSet, mode, tonicSet, tonic, threshold);
}

vector<string> handleLeaderboard(Engine& engine, const Line& line) {
    lex::requireFields(line, {"n"}, {"mode"});
    bool modeSet = lex::hasField(line, "mode");
    string mode = modeSet ? lex::decodeMode(lex::field(line, "mode")) : string();
    int limit = static_cast<int>(lex::decodeInt(lex::field(line, "n"), 1, 20));
    return engine.leaderboard(limit, modeSet, mode);
}

vector<string> handleRollback(Engine& engine, const Line& line) {
    lex::requireFields(line, {"steps"}, {});
    return engine.rollback(static_cast<int>(lex::decodeInt(lex::field(line, "steps"), 1, 10000)));
}

bool dispatch(Engine& engine, const Line& line, vector<string>& output) {
    if (line.command == "EXIT" || line.command == "QUIT") {
        if (!line.fields.empty()) throw CliError{Status::Syntax, ""};
        return false;
    }
    if (line.command == "REGISTER") output = handleRegister(engine, line);
    else if (line.command == "UPDATE") output = handleUpdate(engine, line);
    else if (line.command == "REMOVE") output = handleRemove(engine, line);
    else if (line.command == "ANALYZE") output = handleAnalyze(engine, line);
    else if (line.command == "FILTER") output = handleFilter(engine, line);
    else if (line.command == "LEADERBOARD") output = handleLeaderboard(engine, line);
    else if (line.command == "ROLLBACK") output = handleRollback(engine, line);
    else throw CliError{Status::Syntax, ""};
    return true;
}
}

int main() {
    using namespace engine;
    Engine engine;
    string raw;
    while (getline(cin, raw)) {
        try {
            Line line = lex::tokenizeLine(raw);
            if (!line.present) continue;
            vector<string> output;
            bool keepGoing = dispatch(engine, line, output);
            if (!keepGoing) break;
            for (const string& row : output) cout << row << '\n';
        } catch (const CliError& error) {
            cout << "ERR " << errorCode(error.status);
            if (!error.detail.empty()) cout << ' ' << error.detail;
            cout << '\n';
        } catch (const exception&) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}
