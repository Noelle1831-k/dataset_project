#include "app.hpp"

#include <iostream>

using namespace std;
using namespace scm;

int main() {
    string line;
    bool active = false;
    Colony colony;
    vector<Colony> undo_stack;
    while (getline(cin, line)) {
        vector<string> words = split_words(line);
        if (words.empty()) {
            continue;
        }
        string command = uppercase(words[0]);
        vector<string> args(words.begin() + 1, words.end());
        if (command == "QUIT") {
            if (require_args(args, 0)) {
                break;
            }
            cout << "ERR ARG" << "\n";
        } else if (command == "INIT") {
            if (!require_args(args, 3)) {
                cout << "ERR ARG" << "\n";
                continue;
            }
            string planet = valid_planet(args[0]);
            if (planet.empty()) {
                cout << "ERR PLANET" << "\n";
                continue;
            }
            long long credits = 0;
            long long alloys = 0;
            if (!parse_integer(args[1], 0, 100000000, credits)
                || !parse_integer(args[2], 0, 100000000, alloys)) {
                cout << "ERR ARG" << "\n";
                continue;
            }
            colony = Colony(planet, credits, alloys);
            clear_history(undo_stack);
            active = true;
            cout << "INIT " << planet << " turn=0 credits=" << credits
                << " alloys=" << alloys << " energy=30 food=20 pop=4 cap=4\n";
        } else if (command == "BUILD") {
            if (!require_args(args, 1)) {
                cout << "ERR ARG" << "\n";
                continue;
            }
            if (!active) {
                cout << "ERR NO_INIT" << "\n";
                continue;
            }
            string kind = valid_type(args[0]);
            if (kind.empty()) {
                cout << "ERR TYPE" << "\n";
                continue;
            }
            cout << build_structure(colony, kind, undo_stack) << "\n";
        } else if (command == "UPGRADE") {
            if (!require_args(args, 1)) {
                cout << "ERR ARG" << "\n";
                continue;
            }
            if (!active) {
                cout << "ERR NO_INIT" << "\n";
                continue;
            }
            long long id = 0;
            if (!parse_integer(args[0], 1, 100000000, id)) {
                cout << "ERR ARG" << "\n";
                continue;
            }
            cout << upgrade_structure(colony, static_cast<int>(id), undo_stack) << "\n";
        } else if (command == "DEMOLISH") {
            if (!require_args(args, 1)) {
                cout << "ERR ARG" << "\n";
                continue;
            }
            if (!active) {
                cout << "ERR NO_INIT" << "\n";
                continue;
            }
            long long id = 0;
            if (!parse_integer(args[0], 1, 100000000, id)) {
                cout << "ERR ARG" << "\n";
                continue;
            }
            cout << demolish_structure(colony, static_cast<int>(id), undo_stack) << "\n";
        } else if (command == "STEP") {
            if (!require_args(args, 1)) {
                cout << "ERR ARG" << "\n";
                continue;
            }
            long long ticks = 0;
            if (!parse_integer(args[0], 1, 50, ticks)) {
                cout << "ERR TICKS" << "\n";
                continue;
            }
            if (!active) {
                cout << "ERR NO_INIT" << "\n";
                continue;
            }
            cout << advance_colony(colony, static_cast<int>(ticks), undo_stack) << "\n";
        } else if (command == "UNDO") {
            if (!require_args(args, 0)) {
                cout << "ERR ARG" << "\n";
                continue;
            }
            if (!active) {
                cout << "ERR NO_INIT" << "\n";
                continue;
            }
            Colony previous;
            if (!restore_snapshot(undo_stack, previous)) {
                cout << "ERR NO_UNDO" << "\n";
                continue;
            }
            colony = previous;
            cout << undo_result(colony, undo_stack) << "\n";
        } else if (command == "REPORT") {
            if (args.size() > 1) {
                cout << "ERR ARG" << "\n";
                continue;
            }
            if (!active) {
                cout << "ERR NO_INIT" << "\n";
                continue;
            }
            string kind = "";
            if (args.size() == 1) {
                kind = valid_type(args[0]);
                if (kind.empty() && uppercase(args[0]) != "ALL") {
                    cout << "ERR TYPE" << "\n";
                    continue;
                }
            }
            cout << render_report(colony, kind) << "\n";
        } else {
            cout << "ERR CMD" << "\n";
        }
    }
    return 0;
}
