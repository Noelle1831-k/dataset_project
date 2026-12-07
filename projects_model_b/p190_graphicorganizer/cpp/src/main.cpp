#include "common.hpp"
using namespace std;
using namespace engine;

int engine::run() {
    OperationEngine state;
    string line;
    while (getline(cin, line)) {
        try {
            string command;
            Fields fields;
            if (!parse_line(line, command, fields)) continue;
            if (command == "EXIT" || command == "QUIT") {
                if (!fields.empty()) throw EngineError{Status::BadArg};
                break;
            } else if (command == "GRID") {
                Grid grid = state.set_grid(fields);
                cout << "OK GRID cols=" << grid.cols << " rows=" << grid.rows
                     << " cell=" << grid.cell << " gap=" << grid.gap << '\n';
            } else if (command == "ADD") {
                string id = state.add(fields);
                cout << "OK ADD id=" << id << '\n';
            } else if (command == "UPDATE") {
                string id = state.update(fields);
                cout << "OK UPDATE id=" << id << '\n';
            } else if (command == "REMOVE") {
                string id = state.remove(fields);
                cout << "OK REMOVE id=" << id << '\n';
            } else if (command == "ROLLBACK") {
                pair<i64, i64> result = state.rollback(fields);
                cout << format_rollback(result.first, result.second) << '\n';
            } else if (command == "FILTER") {
                vector<Element> matches = query(state.registry, fields);
                if (matches.empty()) cout << "NONE\n";
                else for (const Element &entry : matches) cout << format_element(entry) << '\n';
            } else if (command == "STATS") {
                require_stat_fields(fields);
                for (const string &out : compute_stats(state.registry, state.grid))
                    cout << out << '\n';
            } else {
                throw EngineError{Status::Unknown};
            }
        } catch (const EngineError &error) {
            cout << "ERR " << status_code(error.code) << '\n';
        }
    }
    return 0;
}

int main() {
    return engine::run();
}
