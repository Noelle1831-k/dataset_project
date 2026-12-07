#include "common.hpp"

using namespace std;
using namespace engine;

int main() {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        string command;
        vector<string> tokens;
        if (!lex::splitLine(line, command, tokens)) {
            continue;
        }
        if (command == "EXIT" || command == "QUIT") {
            return 0;
        }
        vector<Field> fields;
        string error;
        if (!lex::parseFields(tokens, fields, error)) {
            cout << error << '\n';
            continue;
        }
        Result result;
        try {
            if (command == "REGISTER") {
                result = engine.registerTrip(fields);
            } else if (command == "UPDATE") {
                result = engine.updateTrip(fields);
            } else if (command == "START") {
                result = engine.startTrip(fields);
            } else if (command == "COMPLETE") {
                result = engine.completeTrip(fields);
            } else if (command == "REMOVE") {
                result = engine.removeTrip(fields);
            } else if (command == "FILTER") {
                result = engine.filterTrips(fields);
            } else if (command == "REPORT") {
                result = engine.reportTrips(fields);
            } else if (command == "ROLLBACK") {
                result = engine.rollbackTrips(fields);
            } else {
                cout << "ERR UNKNOWN command=" << command << '\n';
                continue;
            }
        } catch (const exception &) {
            cout << "ERR INTERNAL" << '\n';
            continue;
        }
        if (!result.ok) {
            cout << result.error << '\n';
            continue;
        }
        for (const string &output : result.lines) {
            cout << output << '\n';
        }
    }
    return 0;
}
