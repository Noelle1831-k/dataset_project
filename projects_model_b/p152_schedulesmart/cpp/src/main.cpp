#include "common.hpp"

using namespace std;
using namespace engine;

struct Route {
    vector<string> lines;
    bool stop = false;
};

static bool valid_mode(const string &mode) {
    return mode == "priority" || mode == "deadline" || mode == "duration" || mode == "id";
}

static Route dispatch(OperationEngine &app, const string &command,
                      const map<string, string> &args) {
    if (command == "EXIT" || command == "QUIT") {
        if (!args.empty()) {
            return {{"ERR BAD_ARG"}, false};
        }
        return {{}, true};
    }
    if (command == "REGISTER") {
        return {app.create(args), false};
    }
    if (command == "UPDATE") {
        return {app.update(args), false};
    }
    if (command == "REMOVE") {
        return {app.remove(args), false};
    }
    if (command == "ROLLBACK") {
        return {app.rollback(args), false};
    }
    if (command == "INSPECT") {
        if (!only_keys(args, {"id"}) || args.size() != 1) {
            return {{"ERR BAD_ARG"}, false};
        }
        const Task *task = app.registry.get(args.at("id"));
        if (task == nullptr) {
            return {{"ERR NOT_FOUND"}, false};
        }
        return {{"TASK " + render_task(*task)}, false};
    }
    if (command == "REPORT") {
        if (!args.empty()) {
            return {{"ERR BAD_ARG"}, false};
        }
        return {{render_report(summarize(app.registry.all()))}, false};
    }
    if (command == "FILTER") {
        if (!only_keys(args, {"min_priority", "max_deadline", "sort", "limit"})) {
            return {{"ERR BAD_ARG"}, false};
        }
        i64 min_priority = 0;
        i64 max_deadline = 1000000;
        i64 limit = 1000000;
        string mode = "priority";
        auto mode_it = args.find("sort");
        if (mode_it != args.end()) {
            mode = mode_it->second;
        }
        if (!decode_int(args, "min_priority", false, 0, 0, 100, min_priority) ||
            !decode_int(args, "max_deadline", false, 1000000, 0, 1000000, max_deadline) ||
            !decode_int(args, "limit", false, 1000000, 0, 1000000, limit) ||
            !valid_mode(mode)) {
            return {{"ERR BAD_ARG"}, false};
        }
        vector<Task> selected = filter_tasks(app.registry.all(), min_priority,
                                             max_deadline, mode, limit);
        vector<string> lines;
        for (const Task &task : selected) {
            lines.push_back("ROW " + render_task(task));
        }
        lines.push_back("COUNT n=" + to_string(selected.size()));
        return {lines, false};
    }
    if (command == "SCHEDULE") {
        if (!only_keys(args, {"start", "days", "capacity"}) || args.size() != 3) {
            return {{"ERR BAD_ARG"}, false};
        }
        i64 start = 0;
        i64 days = 0;
        i64 capacity = 0;
        if (!decode_int(args, "start", true, 0, 0, 1000000, start) ||
            !decode_int(args, "days", true, 0, 1, 3650, days) ||
            !decode_int(args, "capacity", true, 0, 1, 100000, capacity)) {
            return {{"ERR BAD_ARG"}, false};
        }
        return {schedule_tasks(app.registry.all(), start, days, capacity), false};
    }
    return {{"ERR BAD_CMD"}, false};
}

int main() {
    ios::sync_with_stdio(false);
    OperationEngine app;
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }
        Args parsed;
        string error;
        if (!lex_line(line, parsed, error)) {
            cout << "ERR " << error << '\n';
            continue;
        }
        Route route = dispatch(app, parsed.command, parsed.values);
        for (const string &output : route.lines) {
            cout << output << '\n';
        }
        if (route.stop) {
            break;
        }
    }
    return 0;
}
