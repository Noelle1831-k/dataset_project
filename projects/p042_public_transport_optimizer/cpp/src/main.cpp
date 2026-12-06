#include "app.hpp"

using namespace std;

namespace {

string handle_plan(const Store &store, const vector<string> &args) {
    if (args.size() != 4) {
        return "ERR ARG_COUNT";
    }
    if (!valid_id(args[0]) || !valid_id(args[1])) {
        return "ERR BAD_ID";
    }
    const string &criterion = args[2];
    if (criterion != "TIME" && criterion != "FARE" && criterion != "DIST") {
        return "ERR BAD_METRIC";
    }
    int hops = 0;
    if (!parse_integer(args[3], hops)) {
        return "ERR BAD_INT";
    }
    if (!in_range(hops, 0, MAX_HOPS)) {
        return "ERR RANGE";
    }
    if (!store_has_stop(store, args[0]) || !store_has_stop(store, args[1])) {
        return "ERR NO_STOP";
    }
    PlanState state;
    if (!plan_journey(store, args[0], args[1], criterion, hops, state)) {
        return "ERR NO_PATH";
    }
    string joined = "-";
    if (!state.path.empty()) {
        joined = state.path[0];
        for (size_t index = 1; index < state.path.size(); index += 1) {
            joined += "+" + state.path[index];
        }
    }
    ostringstream report;
    report << "PATH " << state.totals[0] << " " << state.totals[1] << " "
           << state.totals[2] << " " << state.totals[3] << " " << joined;
    return report.str();
}

string handle_query(const Store &store, const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR ARG_COUNT";
    }
    if (!valid_id(args[0])) {
        return "ERR BAD_ID";
    }
    int bound = 0;
    if (!parse_integer(args[1], bound)) {
        return "ERR BAD_INT";
    }
    if (!in_range(bound, 0, MAX_MINUTES)) {
        return "ERR RANGE";
    }
    if (!store_has_stop(store, args[0])) {
        return "ERR NO_STOP";
    }
    vector<Route> rows = query_departures(store, args[0], bound);
    if (rows.empty()) {
        return "NONE";
    }
    ostringstream report;
    for (size_t index = 0; index < rows.size(); index += 1) {
        if (index > 0) {
            report << "\n";
        }
        report << "ROUTE " << rows[index].id << " " << rows[index].to << " "
               << rows[index].minutes << " " << rows[index].fare << " " << rows[index].dist;
    }
    return report.str();
}

string handle_rank(const Store &store, const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR ARG_COUNT";
    }
    int k = 0;
    if (!parse_integer(args[0], k)) {
        return "ERR BAD_INT";
    }
    if (!in_range(k, 1, 100000)) {
        return "ERR RANGE";
    }
    const string &metric = args[1];
    if (metric != "OUT" && metric != "IN" && metric != "REACH") {
        return "ERR BAD_METRIC";
    }
    vector<pair<string, int> > rows;
    ranking_top_stops(store, k, metric, rows);
    if (rows.empty()) {
        return "NONE";
    }
    ostringstream report;
    for (size_t index = 0; index < rows.size(); index += 1) {
        if (index > 0) {
            report << "\n";
        }
        report << "RANK " << rows[index].first << " " << rows[index].second;
    }
    return report.str();
}

}  // namespace

string dispatch_command(Store &store, History &history, const vector<string> &tokens) {
    string command = upper_copy(tokens[0]);
    vector<string> args;
    for (size_t index = 1; index < tokens.size(); index += 1) {
        args.push_back(tokens[index]);
    }
    if (command == "STOP_ADD") {
        string code = mutation_stop_add(store, history, args);
        if (!code.empty()) {
            return "ERR " + code;
        }
        int zone = store.stops.find(args[0])->second.zone;
        return "OK STOP " + args[0] + " " + to_string(zone);
    }
    if (command == "ROUTE_ADD") {
        string code = mutation_route_add(store, history, args);
        if (!code.empty()) {
            return "ERR " + code;
        }
        return "OK ROUTE " + args[0];
    }
    if (command == "ROUTE_UPD") {
        string code = mutation_route_upd(store, history, args);
        if (!code.empty()) {
            return "ERR " + code;
        }
        return "OK UPD " + args[0];
    }
    if (command == "ROUTE_DEL") {
        string code = mutation_route_del(store, history, args);
        if (!code.empty()) {
            return "ERR " + code;
        }
        return "OK DEL " + args[0];
    }
    if (command == "PLAN") {
        return handle_plan(store, args);
    }
    if (command == "QUERY") {
        return handle_query(store, args);
    }
    if (command == "RANK") {
        return handle_rank(store, args);
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return "ERR ARG_COUNT";
        }
        string kind = history_undo(history, store);
        if (kind.empty()) {
            return "ERR NO_HISTORY";
        }
        return "OK UNDO " + kind;
    }
    if (command == "STATS") {
        if (!args.empty()) {
            return "ERR ARG_COUNT";
        }
        return analytics_summarize(store);
    }
    return "ERR UNKNOWN";
}

int run_stream(istream &in, ostream &out) {
    Store store;
    History history;
    string line;
    while (getline(in, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty() || is_comment(tokens)) {
            continue;
        }
        if (upper_copy(tokens[0]) == "QUIT") {
            break;
        }
        out << dispatch_command(store, history, tokens) << "\n";
    }
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    return run_stream(cin, cout);
}
