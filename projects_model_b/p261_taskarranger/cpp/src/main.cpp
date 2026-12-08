#include "common.hpp"
using namespace std;
using namespace engine;

pair<vector<string>, bool> engine::route(const string &command, const Fields &fields,
                                         OperationEngine &engineRef) {
    if (command == "REGISTER") {
        exact(fields, {"id", "title", "cat", "priority", "duration", "deadline"});
        return {engineRef.registerTask(fields), false};
    }
    if (command == "UPDATE") {
        exact(fields, {"id", "key", "value"});
        return {engineRef.update(fields), false};
    }
    if (command == "REMOVE") {
        exact(fields, {"id"});
        return {engineRef.remove(fields), false};
    }
    if (command == "SCHEDULE") {
        permit(fields, {"capacity", "category"});
        need(fields, {"capacity"});
        return {engineRef.schedule(fields), false};
    }
    if (command == "FILTER") {
        permit(fields, {"category", "status", "minprio"});
        return {filterLines(engineRef.repository().tasks(), fields), false};
    }
    if (command == "REPORT") {
        exact(fields, {});
        return {reportLines(engineRef.repository().tasks()), false};
    }
    if (command == "ROLLBACK") {
        exact(fields, {"steps"});
        return {engineRef.rollback(fields), false};
    }
    if (command == "EXIT" || command == "QUIT") {
        exact(fields, {});
        return {{}, true};
    }
    throw CliError("UNKNOWN_CMD");
}

int engine::run() {
    Repository repository;
    Journal journal;
    OperationEngine operationEngine(repository, journal);
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }
        try {
            Line parsed = tokenize(line);
            pair<vector<string>, bool> outcome =
                route(parsed.command, parsed.fields, operationEngine);
            for (const string &text : outcome.first) {
                cout << text << '\n';
            }
            if (outcome.second) {
                break;
            }
        } catch (const CliError &error) {
            cout << "ERR " << error.code() << '\n';
        } catch (const exception &) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}

int main() {
    return engine::run();
}
