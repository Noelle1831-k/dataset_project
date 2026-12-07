#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> executeCommand(OperationEngine &engine, const MetricsCalculator &metrics,
                              const vector<string> &tokens) {
    string command = upperText(tokens[0]);
    if (command == "REGISTER") {
        requireArgc(tokens, 5, "REGISTER uid goal level equip");
        return engine.registerUser(tokens[1], tokens[2], tokens[3], tokens[4]);
    }
    if (command == "LOG") {
        requireArgc(tokens, 5, "LOG uid exercise minutes rpe");
        return engine.logWorkout(tokens[1], tokens[2], tokens[3], tokens[4]);
    }
    if (command == "PLAN") {
        requireArgc(tokens, 2, "PLAN uid");
        return engine.buildPlan(tokens[1]);
    }
    if (command == "FILTER") {
        requireArgc(tokens, 4, "FILTER goal level equip");
        return filterCatalog(tokens[1], tokens[2], tokens[3]);
    }
    if (command == "REPORT") {
        requireArgc(tokens, 2, "REPORT uid");
        return metrics.report(engine.registry, tokens[1]);
    }
    if (command == "LEADERBOARD") {
        requireArgc(tokens, 2, "LEADERBOARD k");
        return leaderboard(engine.registry, tokens[1]);
    }
    if (command == "ROLLBACK") {
        requireArgc(tokens, 2, "ROLLBACK n");
        i64 count = decodeInt(tokens[1], "n", true, 1, true, 50);
        i64 applied = engine.journal.rollback(engine.registry, count);
        return {"OK ROLLBACK " + to_string(applied)};
    }
    throw EngineError(Status::BadArg, "SYNTAX", command);
}

} // namespace

int main(void) {
    OperationEngine engine;
    MetricsCalculator metrics;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenizeLine(line);
        if (tokens.empty()) {
            continue;
        }
        string command = upperText(tokens[0]);
        if (command == "EXIT" || command == "QUIT") {
            if (tokens.size() != 1) {
                cout << "ERR SYNTAX" << '\n';
                continue;
            }
            break;
        }
        try {
            vector<string> output = executeCommand(engine, metrics, tokens);
            for (const string &row : output) {
                cout << row << '\n';
            }
        } catch (const EngineError &error) {
            cout << "ERR " << error.code() << '\n';
        } catch (...) {
            cout << "ERR SYNTAX" << '\n';
        }
    }
    return 0;
}
