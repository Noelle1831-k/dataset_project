#include "common.hpp"

using namespace std;
using namespace engine;

static void reportError(Status code) {
    cout << "ERR " << errorName(code) << '\n';
}

int main() {
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        const vector<string> tokens = tokenize(line);
        if (tokens.empty()) continue;
        const string &command = tokens[0];
        if (command == "EXIT" || command == "QUIT") break;
        if (!knownCommand(command)) {
            reportError(Status::Command);
            continue;
        }
        if (command == "REGISTER") {
            if (tokens.size() != 4) {
                reportError(Status::BadArg);
                continue;
            }
            if (!validId(tokens[1])) {
                reportError(Status::Syntax);
                continue;
            }
            if (!validField(tokens[2])) {
                reportError(Status::Field);
                continue;
            }
            i64 tier = 0;
            if (!parseInteger(tokens[3], 1, 5, tier)) {
                reportError(Status::Tier);
                continue;
            }
            const Result result = operations.registerExperiment(tokens[1], tokens[2], static_cast<int>(tier));
            if (result.code != Status::Ok) reportError(result.code);
            else cout << result.line << '\n';
            continue;
        }
        if (command == "RUN") {
            if (tokens.size() != 3) {
                reportError(Status::BadArg);
                continue;
            }
            if (!validId(tokens[1])) {
                reportError(Status::Syntax);
                continue;
            }
            i64 samples = 0;
            if (!parseInteger(tokens[2], 1, 200, samples)) {
                reportError(Status::Range);
                continue;
            }
            const Result result = operations.run(tokens[1], samples);
            if (result.code != Status::Ok) reportError(result.code);
            else cout << result.line << '\n';
            continue;
        }
        if (command == "UPDATE") {
            if (tokens.size() != 3) {
                reportError(Status::BadArg);
                continue;
            }
            if (!validId(tokens[1])) {
                reportError(Status::Syntax);
                continue;
            }
            i64 tier = 0;
            if (!parseInteger(tokens[2], 1, 5, tier)) {
                reportError(Status::Tier);
                continue;
            }
            const Result result = operations.update(tokens[1], static_cast<int>(tier));
            if (result.code != Status::Ok) reportError(result.code);
            else cout << result.line << '\n';
            continue;
        }
        if (command == "REMOVE" || command == "ROLLBACK") {
            if (tokens.size() != 2) {
                reportError(Status::BadArg);
                continue;
            }
            if (!validId(tokens[1])) {
                reportError(Status::Syntax);
                continue;
            }
            const Result result = command == "REMOVE" ? operations.remove(tokens[1])
                                                       : operations.rollback(tokens[1]);
            if (result.code != Status::Ok) reportError(result.code);
            else cout << result.line << '\n';
            continue;
        }
        if (command == "FILTER") {
            const vector<string> allowed = {"field", "status", "min", "sort", "limit"};
            Pairs pairs;
            if (!decodePairs(vector<string>(tokens.begin() + 1, tokens.end()), allowed, pairs)) {
                reportError(Status::BadArg);
                continue;
            }
            Query query;
            const Status queryStatus = buildQuery(pairs, query);
            if (queryStatus != Status::Ok) {
                reportError(queryStatus);
                continue;
            }
            const FilterResult filtered = filterExperiments(registry, query);
            for (const string &output : renderFilter(filtered)) cout << output << '\n';
            continue;
        }
        if (tokens.size() != 1) {
            reportError(Status::BadArg);
            continue;
        }
        for (const string &output : renderReport(evaluateMetrics(registry))) cout << output << '\n';
    }
    return 0;
}
