#include "common.hpp"

#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;
using namespace engine;

int main() {
    Engine state;
    string raw;
    while (getline(cin, raw)) {
        try {
            LexLine line;
            if (!lex_parse_line(raw, &line)) {
                continue;
            }
            vector<string> outputs;
            if (line.command == "EXIT" || line.command == "QUIT") {
                lex_require_no_args(line);
                break;
            }
            if (line.command == "INIT") {
                outputs.push_back(state.initialize(line));
            } else if (line.command == "TARGET") {
                outputs.push_back(state.add_target(line));
            } else if (line.command == "ENGAGE") {
                outputs.push_back(state.engage(line));
            } else if (line.command == "UNDO") {
                outputs.push_back(state.undo(line));
            } else if (line.command == "FILTER") {
                if (!state.mission.initialized) {
                    throw runtime_error("NO_MISSION");
                }
                outputs = search_execute(state.registry, line);
            } else if (line.command == "REPORT") {
                lex_require_no_args(line);
                outputs.push_back(state.report());
            } else if (line.command == "STATS") {
                lex_require_no_args(line);
                if (!state.mission.initialized) {
                    throw runtime_error("NO_MISSION");
                }
                outputs.push_back(metrics_summarize(state.registry));
            } else {
                throw runtime_error("UNKNOWN_CMD");
            }
            for (const string &output : outputs) {
                cout << output << '\n';
            }
        } catch (const exception &error) {
            cout << "ERR " << error.what() << '\n';
        } catch (...) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
