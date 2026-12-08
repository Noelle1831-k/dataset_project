#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool isBlank(const string& line) {
    return line.find_first_not_of(" \t\r\n") == string::npos;
}

}  // namespace

int main() {
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (isBlank(line)) continue;
        vector<string> tokens;
        if (!tokenizeLine(line, tokens)) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        uppercase(tokens[0]);
        const string& command = tokens[0];
        vector<string> args(tokens.begin() + 1, tokens.end());
        if (command == "EXIT" || command == "QUIT") {
            if (!args.empty()) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            break;
        }
        string output;
        if (command == "REGISTER") {
            output = operations.registerPet(args);
        } else if (command == "TRAIN") {
            output = operations.train(args);
        } else if (command == "REMOVE") {
            output = operations.remove(args);
        } else if (command == "ROLLBACK") {
            output = operations.rollback(args);
        } else if (command == "FILTER") {
            output = applyFilter(registry, args);
        } else if (command == "LEADERBOARD") {
            output = leaderboard(registry, args);
        } else if (command == "REPORT" && args.empty()) {
            output = MetricsCalculator(registry).report();
        } else {
            output = "ERR COMMAND";
            if (command == "REPORT") output = "ERR SYNTAX";
        }
        cout << output << "\n";
    }
    return 0;
}
