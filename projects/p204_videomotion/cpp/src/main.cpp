#include "app.hpp"

#include <iostream>

using namespace std;

static vector<string> run_command(const string &line, Store &store, Mutations &mutations) {
    vector<string> items = parser::tokens(line);
    const string &command = items[0];
    if (command == "ADD") {
        Event request = parser::parse_event_args(items);
        if (!mutations.add(request.ident, request.start, request.end, request.score)) {
            return {"ERR DUP_ID"};
        }
        return {"OK ADD " + to_string(request.ident)};
    }
    if (command == "UPDATE") {
        Event request = parser::parse_event_args(items);
        if (!mutations.update(request.ident, request.start, request.end, request.score)) {
            return {"ERR NOT_FOUND"};
        }
        return {"OK UPDATE " + to_string(request.ident)};
    }
    if (command == "DELETE") {
        parser::require_count(items, 2);
        int ident = parser::parse_int(items[1], 1, MAX_ID);
        if (!mutations.remove(ident)) {
            return {"ERR NOT_FOUND"};
        }
        return {"OK DELETE " + to_string(ident)};
    }
    if (command == "UNDO") {
        parser::require_count(items, 1);
        int ident = mutations.undo();
        if (ident == 0) {
            return {"ERR NO_UNDO"};
        }
        return {"OK UNDO " + to_string(ident)};
    }
    if (command == "QUERY") {
        parser::require_count(items, 3);
        int low = parser::parse_int(items[1], 0, MAX_TIME);
        int high = parser::parse_int(items[2], 0, MAX_TIME);
        if (low >= high) {
            throw CommandError("ERR ARG");
        }
        vector<Event> selected = query::query_range(store, low, high);
        vector<string> output;
        output.push_back("OK QUERY " + to_string(selected.size()));
        for (size_t index = 0; index < selected.size(); index += 1) {
            const Event &event = selected[index];
            output.push_back("E " + to_string(event.ident) + " " + to_string(event.start) +
                             " " + to_string(event.end) + " " + to_string(event.score));
        }
        return output;
    }
    if (command == "RANK") {
        parser::require_count(items, 2);
        int limit = parser::parse_int(items[1], 1, 1000000);
        vector<Event> selected = ranking::top_events(store, limit);
        vector<string> output;
        output.push_back("OK RANK " + to_string(selected.size()));
        for (size_t index = 0; index < selected.size(); index += 1) {
            const Event &event = selected[index];
            output.push_back("R " + to_string(event.ident) + " " + to_string(event.score));
        }
        return output;
    }
    if (command == "STATS") {
        parser::require_count(items, 1);
        analytics::Summary summary = analytics::summarize(store);
        string row = "OK STATS " + to_string(summary.count) + " " +
                     to_string(summary.total_duration) + " " + to_string(summary.coverage) +
                     " " + to_string(summary.mean_score) + " " +
                     to_string(summary.median_score);
        return {row};
    }
    return {"ERR CMD"};
}

int main() {
    Store store;
    History history;
    Mutations mutations(store, history);
    string raw;
    while (getline(cin, raw)) {
        size_t first = raw.find_first_not_of(" \t\r");
        if (first == string::npos) {
            continue;
        }
        size_t last = raw.find_last_not_of(" \t\r");
        string line = raw.substr(first, last - first + 1);
        if (line == "QUIT") {
            break;
        }
        try {
            vector<string> output = run_command(line, store, mutations);
            for (size_t index = 0; index < output.size(); index += 1) {
                cout << output[index] << '\n';
            }
        } catch (const CommandError &failure) {
            cout << failure.code << '\n';
        }
    }
    return 0;
}
