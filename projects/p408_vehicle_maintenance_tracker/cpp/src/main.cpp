#include "app.hpp"

#include <iostream>

using namespace std;

int main() {
    Store store;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens;
        if (!split_line(line, tokens)) {
            continue;
        }
        Parsed parsed = parse_command(tokens);
        if (parsed.is_error) {
            cout << "ERR " << parsed.err << "\n";
            continue;
        }
        if (parsed.is_quit) {
            break;
        }
        if (parsed.cmd == "ADD") {
            Vehicle *vehicle = NULL;
            string err = add_vehicle(store, parsed, vehicle);
            if (!err.empty()) {
                cout << "ERR " << err << "\n";
            } else {
                cout << "OK ADD " << vehicle->vid << " " << vehicle->next_due
                     << "\n";
            }
        } else if (parsed.cmd == "SERVICE") {
            Vehicle *vehicle = NULL;
            string err = service_vehicle(store, parsed, vehicle);
            if (!err.empty()) {
                cout << "ERR " << err << "\n";
            } else {
                cout << "OK SERVICE " << vehicle->vid << " "
                     << vehicle->next_due << " " << vehicle->total_cost << " "
                     << vehicle->service_count << "\n";
            }
        } else if (parsed.cmd == "DRIVE") {
            Vehicle *vehicle = NULL;
            string err = drive_vehicle(store, parsed, vehicle);
            if (!err.empty()) {
                cout << "ERR " << err << "\n";
            } else {
                cout << "OK DRIVE " << vehicle->vid << " " << vehicle->odometer
                     << " " << due_status(*vehicle) << "\n";
            }
        } else if (parsed.cmd == "DUE") {
            vector<DueRow> rows = due_list(store, parsed.a);
            cout << "DUE " << rows.size() << "\n";
            for (size_t i = 0; i < rows.size(); i += 1) {
                cout << "D " << rows[i].vid << " " << rows[i].remaining << " "
                     << rows[i].next_due << "\n";
            }
        } else if (parsed.cmd == "HIST") {
            Vehicle *vehicle = store.find(parsed.vid);
            if (vehicle == NULL) {
                cout << "ERR NOENT\n";
            } else {
                cout << history_header(*vehicle) << "\n";
                vector<Event> rows = history_rows(*vehicle);
                for (size_t i = 0; i < rows.size(); i += 1) {
                    cout << "E " << rows[i].mileage << " " << rows[i].cost
                         << " " << rows[i].stype << "\n";
                }
            }
        } else if (parsed.cmd == "RANK") {
            vector<RankRow> rows = ranked_rows(store, parsed.a);
            cout << rank_header(rows.size(), store) << "\n";
            for (size_t i = 0; i < rows.size(); i += 1) {
                cout << "V " << rows[i].rank << " " << rows[i].vid << " "
                     << rows[i].metric << " " << rows[i].total_cost << " "
                     << rows[i].count << "\n";
            }
        } else if (parsed.cmd == "UNDO") {
            string kind = undo(store);
            if (kind.empty()) {
                cout << "ERR EMPTY\n";
            } else {
                cout << "OK UNDO " << kind << "\n";
            }
        }
    }
    return 0;
}
