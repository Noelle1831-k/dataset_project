#include "common.hpp"
using namespace std;
using namespace engine;

static void printError(Status status) {
    cout << "ERR " << codeName(status) << "\n";
}

int main(void) {
    Registry registry;
    JournalLog journal;
    OperationEngine operations(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        try {
            optional<Command> parsed = parseLine(raw);
            if (!parsed.has_value()) continue;
            Command command = *parsed;
            if (command.error != Status::Ok) {
                printError(command.error);
                continue;
            }
            vector<string> lines;
            if (command.name == "EXIT" || command.name == "QUIT") {
                cout << "BYE\n";
                break;
            } else if (command.name == "ADD" || command.name == "UPDATE" ||
                       command.name == "REMOVE" || command.name == "ROLLBACK") {
                Status status = Status::BadCmd;
                if (command.name == "ADD") status = operations.add(command.fields, lines);
                if (command.name == "UPDATE") status = operations.update(command.fields, lines);
                if (command.name == "REMOVE") status = operations.remove(command.fields, lines);
                if (command.name == "ROLLBACK") status = operations.rollback(command.fields, lines);
                if (status != Status::Ok) printError(status);
                else for (const string &line : lines) cout << line << "\n";
            } else if (command.name == "FILTER") {
                vector<Trip> rows;
                Status status = filterTrips(registry.all(), command.fields, rows);
                if (status != Status::Ok) {
                    printError(status);
                } else {
                    cout << "FILTER count=" << rows.size() << "\n";
                    for (const Trip &trip : rows) cout << renderRow(trip) << "\n";
                }
            } else if (command.name == "LEADERBOARD") {
                vector<Trip> rows;
                string metric;
                Status status = leaderboard(registry.all(), command.fields, metric, rows);
                if (status != Status::Ok) {
                    printError(status);
                } else {
                    cout << "LEADERBOARD key=" << metric << " count=" << rows.size() << "\n";
                    for (size_t index = 0; index < rows.size(); ++index) {
                        cout << renderRank(static_cast<int>(index + 1), rows[index], metric) << "\n";
                    }
                }
            } else if (command.name == "REPORT") {
                string line;
                Status status = computeReport(registry.all(), command.fields, line);
                if (status != Status::Ok) printError(status);
                else cout << line << "\n";
            }
        } catch (const exception &) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
