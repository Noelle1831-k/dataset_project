#include "app.hpp"

#include <iostream>

using namespace std;

static vector<string> runList(Store &store, const vector<string> &args) {
    vector<Task> picked;
    string err;
    vector<string> lines;
    if (!selectTasks(store, args, picked, err)) {
        lines.push_back(err);
        return lines;
    }
    lines.push_back("COUNT " + to_string(picked.size()));
    for (size_t i = 0; i < picked.size(); i += 1) {
        lines.push_back(taskRow(picked[i]));
    }
    return lines;
}

static vector<string> runRank(Store &store, const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR ARG");
        return lines;
    }
    int limit = 0;
    if (!parseInteger(args[0], limit)) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    if (limit < 1 || limit > 100) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    vector<Task> ordered = rankTasks(store, limit);
    lines.push_back("COUNT " + to_string(ordered.size()));
    for (size_t i = 0; i < ordered.size(); i += 1) {
        lines.push_back(to_string(i + 1) + " " + ordered[i].id + " " + to_string(scoreOf(ordered[i])));
    }
    return lines;
}

static vector<string> runPlan(Store &store, const vector<string> &args) {
    vector<string> lines;
    if (!args.empty()) {
        lines.push_back("ERR ARG");
        return lines;
    }
    vector<PlanEntry> plan = planSlots(store);
    lines.push_back("PLAN " + to_string(plan.size()));
    for (size_t i = 0; i < plan.size(); i += 1) {
        lines.push_back(plan[i].id + " " + to_string(plan[i].effStart) + " " + to_string(plan[i].effEnd) + " " + to_string(plan[i].slack));
    }
    return lines;
}

vector<string> dispatch(Store &store, Journal &journal, const vector<string> &tokens) {
    vector<string> lines;
    string command = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    string text;
    if (command == "ADD") {
        text = handleAdd(store, journal, args);
    } else if (command == "UPD") {
        text = handleUpdate(store, journal, args);
    } else if (command == "PROG") {
        text = handleProgress(store, journal, args);
    } else if (command == "DEL") {
        text = handleDelete(store, journal, args);
    } else if (command == "UNDO") {
        if (!args.empty()) {
            lines.push_back("ERR ARG");
            return lines;
        }
        string id = undoLast(store, journal);
        if (id.empty()) {
            lines.push_back("ERR UNDERFLOW");
        } else {
            lines.push_back("OK UNDO " + id);
        }
        return lines;
    } else if (command == "LIST") {
        return runList(store, args);
    } else if (command == "RANK") {
        return runRank(store, args);
    } else if (command == "PLAN") {
        return runPlan(store, args);
    } else if (command == "STATS") {
        if (!args.empty()) {
            lines.push_back("ERR ARG");
            return lines;
        }
        return statsLines(store);
    } else {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    lines.push_back(text);
    return lines;
}

int main() {
    Store store;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> out = dispatch(store, journal, tokens);
        for (size_t i = 0; i < out.size(); i += 1) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}
