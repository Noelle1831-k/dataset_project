#include "app.hpp"

using namespace std;

vector<string> query_list(Store &store, const vector<string> &args) {
    vector<string> lines;
    if (args.size() > 1) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    bool filtered = false;
    string group;
    if (args.size() == 1) {
        if (!is_name(args[0])) {
            lines.push_back("ERR NAME");
            return lines;
        }
        filtered = true;
        group = args[0];
    }
    vector<string> rows;
    vector<Variable> ordered = store.ordered();
    for (int pos = 0; pos < static_cast<int>(ordered.size()); pos += 1) {
        Variable &var = ordered[pos];
        if (filtered && var.group != group) {
            continue;
        }
        rows.push_back("VAR " + var.name + " " + var.group + " " +
                       to_string(var.count()));
    }
    lines.push_back("LIST " + to_string(rows.size()));
    for (int pos = 0; pos < static_cast<int>(rows.size()); pos += 1) {
        lines.push_back(rows[pos]);
    }
    return lines;
}

vector<string> query_range(Store &store, const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 3) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    int low = 0;
    int high = 0;
    if (!parse_index(args[1], low) || !parse_index(args[2], high)) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    if (low > high) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    Variable *var = store.lookup(args[0]);
    if (var == nullptr) {
        lines.push_back("ERR NOENT");
        return lines;
    }
    vector<string> rows;
    for (int pos = 0; pos < var->count(); pos += 1) {
        Sample &pair = var->samples[pos];
        if (pair.index < low || pair.index > high) {
            continue;
        }
        rows.push_back("PT " + to_string(pair.index) + " " +
                       to_string(pair.value));
    }
    lines.push_back("RANGE " + args[0] + " " + to_string(rows.size()));
    for (int pos = 0; pos < static_cast<int>(rows.size()); pos += 1) {
        lines.push_back(rows[pos]);
    }
    return lines;
}
