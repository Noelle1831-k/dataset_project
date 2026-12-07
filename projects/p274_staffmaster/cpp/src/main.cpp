#include "app.hpp"

#include <iostream>

using namespace std;

string handleReport(const State &state, const vector<string> &words) {
    if (words.size() < 2) {
        throw CommandError("ARG");
    }
    string mode = normalizeUpper(words[1]);
    if (mode == "STATE") {
        if (words.size() != 2) {
            throw CommandError("ARG");
        }
        return stateLine(state);
    }
    if (mode == "STATS") {
        if (words.size() != 2) {
            throw CommandError("ARG");
        }
        return statsLine(state);
    }
    if (mode == "TOP") {
        if (words.size() != 3) {
            throw CommandError("ARG");
        }
        int count = parseInteger(words[2], 1, 200);
        return topLine(state, count);
    }
    if (mode == "FILTER") {
        if (words.size() != 5) {
            throw CommandError("ARG");
        }
        vector<Employee> found = filterEmployees(state, words[2], words[3], words[4]);
        return filterLine(found);
    }
    throw CommandError("REPORT");
}

template <typename Function>
auto mutate(State &state, History &history, const string &label, Function operation)
    -> decltype(operation()) {
    Snapshot snapshot = history.makeSnapshot(state, label);
    auto result = operation();
    history.push(snapshot);
    return result;
}

string route(State &state, History &history, const vector<string> &words) {
    string command = normalizeUpper(words[0]);
    if (command == "INIT") {
        if (words.size() != 3) {
            throw CommandError("ARG");
        }
        int capacity = parseInteger(words[1], 1, 200);
        int budget = parseInteger(words[2], 0, 1000000);
        State next = freshState(capacity, budget);
        state = next;
        history.reset();
        return "OK INIT " + to_string(capacity) + " " + to_string(budget);
    }
    if (!state.ready) {
        throw CommandError("STATE");
    }
    if (command == "HIRE") {
        vector<string> args(words.begin() + 1, words.end());
        string eid = mutate(state, history, "HIRE", [&state, &args]() {
            return hire(state, args);
        });
        return "OK HIRE " + eid;
    }
    if (command == "ACT") {
        if (words.size() < 4) {
            throw CommandError("ARG");
        }
        string eid = words[1];
        string action = words[2];
        for (size_t i = 0; i < action.size(); i += 1) {
            if (action[i] >= 'A' && action[i] <= 'Z') {
                action[i] = static_cast<char>(action[i] - 'A' + 'a');
            }
        }
        vector<string> args(words.begin() + 3, words.end());
        mutate(state, history, "ACT", [&state, &eid, &action, &args]() {
            return act(state, eid, action, args);
        });
        return "OK ACT " + eid + " " + action;
    }
    if (command == "FIRE") {
        if (words.size() != 2) {
            throw CommandError("ARG");
        }
        string eid = mutate(state, history, "FIRE", [&state, &words]() {
            return fire(state, words[1]);
        });
        return "OK FIRE " + eid;
    }
    if (command == "TICK") {
        if (words.size() != 2) {
            throw CommandError("ARG");
        }
        int weeks = parseInteger(words[1], 1, 52);
        int payroll = mutate(state, history, "TICK", [&state, weeks]() {
            return tick(state, weeks);
        });
        return tickLine(state, payroll);
    }
    if (command == "UNDO") {
        if (words.size() != 1) {
            throw CommandError("ARG");
        }
        return "OK UNDO " + history.restore(state);
    }
    if (command == "REPORT") {
        return handleReport(state, words);
    }
    throw CommandError("CMD");
}

int main(void) {
    State state;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> words = splitLine(line);
        if (words.empty()) {
            continue;
        }
        if (normalizeUpper(words[0]) == "QUIT") {
            break;
        }
        try {
            cout << route(state, history, words) << '\n';
        } catch (const CommandError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (...) {
            cout << "ERR INTERNAL" << '\n';
        }
    }
    return 0;
}
