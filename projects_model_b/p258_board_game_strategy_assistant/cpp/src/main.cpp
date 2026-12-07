#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct App {
    Repository repository;
    JournalLog journal;
    OperationEngine operations;
    SearchService search;
    MetricsCalculator metrics;

    App()
        : repository(), journal(),
          operations(repository, journal), search(), metrics() {}
};

vector<string> route(App& app, const string& command, const Fields& fields) {
    if (command == "INIT") {
        return app.operations.initialize(fields);
    }
    if (command == "DEPLOY") {
        return app.operations.deploy(fields);
    }
    if (command == "MOVE") {
        return app.operations.move(fields);
    }
    if (command == "ENGAGE") {
        return app.operations.engage(fields);
    }
    if (command == "ROLLBACK") {
        return app.operations.rollback(fields);
    }
    if (command == "FILTER") {
        return app.search.filter(app.repository, fields);
    }
    if (command == "REPORT") {
        return app.metrics.report(app.repository, fields);
    }
    throw CliError{Status::BadArg, "UNKNOWN_COMMAND"};
}

bool isBlank(const string& raw) {
    for (char value : raw) {
        if (!isspace(static_cast<unsigned char>(value))) {
            return false;
        }
    }
    return true;
}
}

int main() {
    ios::sync_with_stdio(false);
    App app;
    string raw;
    while (getline(cin, raw)) {
        if (isBlank(raw)) {
            continue;
        }
        try {
            LexLine line = lex::parseLine(raw);
            if (line.command == "EXIT" || line.command == "QUIT") {
                return 0;
            }
            vector<string> output = route(app, line.command, line.fields);
            for (const string& text : output) {
                cout << text << '\n';
            }
        } catch (const CliError& error) {
            cout << "ERR " << error.code << '\n';
        } catch (...) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
