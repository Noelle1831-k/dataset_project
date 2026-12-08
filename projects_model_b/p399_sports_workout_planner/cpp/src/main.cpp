#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct Dispatch {
    vector<string> lines;
    bool stop;
};

vector<string> command_plan(const vector<string>& tokens,
                            OperationEngine& operations) {
    if (tokens.size() != 6) {
        return {"ERR ARG"};
    }
    string id;
    string sport;
    string goal;
    i64 weeks = 0;
    i64 weekly = 0;
    const bool valid = parse_id(tokens[1], id) &&
                       parse_choice(tokens[2], sports(), sport) &&
                       parse_choice(tokens[3], goals(), goal) &&
                       parse_integer(tokens[4], 1, 12, weeks) &&
                       parse_integer(tokens[5], 1, 14, weekly);
    if (!valid) {
        return {"ERR ARG"};
    }
    return operations.create(id, sport, goal, static_cast<int>(weeks),
                             static_cast<int>(weekly));
}

vector<string> command_log(const vector<string>& tokens,
                           OperationEngine& operations) {
    if (tokens.size() != 6) {
        return {"ERR ARG"};
    }
    string id;
    i64 sets = 0;
    i64 reps = 0;
    i64 load = 0;
    i64 rpe = 0;
    const bool valid = parse_id(tokens[1], id) &&
                       parse_integer(tokens[2], 1, 12, sets) &&
                       parse_integer(tokens[3], 1, 100, reps) &&
                       parse_integer(tokens[4], 0, 400, load) &&
                       parse_integer(tokens[5], 1, 10, rpe);
    if (!valid) {
        return {"ERR ARG"};
    }
    return operations.log(id, static_cast<int>(sets), static_cast<int>(reps),
                          static_cast<int>(load), static_cast<int>(rpe));
}

vector<string> command_adjust(const vector<string>& tokens,
                              OperationEngine& operations) {
    if (tokens.size() != 4) {
        return {"ERR ARG"};
    }
    string id;
    string goal;
    i64 weekly = 0;
    const bool valid = parse_id(tokens[1], id) &&
                       parse_integer(tokens[2], 1, 14, weekly) &&
                       parse_choice(tokens[3], goals(), goal);
    if (!valid) {
        return {"ERR ARG"};
    }
    return operations.adjust(id, static_cast<int>(weekly), goal);
}

vector<string> command_report(const vector<string>& tokens, Registry& registry) {
    if (tokens.size() != 2) {
        return {"ERR ARG"};
    }
    string id;
    if (!parse_id(tokens[1], id)) {
        return {"ERR ARG"};
    }
    Plan* plan = registry.get(id);
    if (plan == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    return render_report(*plan);
}

vector<string> command_rank(const vector<string>& tokens, Registry& registry) {
    if (tokens.size() != 4) {
        return {"ERR ARG"};
    }
    string sport;
    string metric;
    i64 limit = 0;
    const bool valid = parse_choice(tokens[1], sports(), sport) &&
                       parse_choice(tokens[2], metrics(), metric) &&
                       parse_integer(tokens[3], 1, 10, limit);
    if (!valid) {
        return {"ERR ARG"};
    }
    return render_rank(sport, metric,
                       rank_plans(registry, sport, metric,
                                  static_cast<int>(limit)));
}

Dispatch handle(const vector<string>& tokens, OperationEngine& operations,
                Registry& registry, Journal& journal) {
    const string command = uppercase(tokens[0]);
    if (command == "EXIT" || command == "QUIT") {
        return {tokens.size() == 1 ? vector<string>() : vector<string>{"ERR ARG"},
                true};
    }
    if (command == "PLAN") {
        return {command_plan(tokens, operations), false};
    }
    if (command == "LOG") {
        return {command_log(tokens, operations), false};
    }
    if (command == "ADJUST") {
        return {command_adjust(tokens, operations), false};
    }
    if (command == "REPORT") {
        return {command_report(tokens, registry), false};
    }
    if (command == "RANK") {
        return {command_rank(tokens, registry), false};
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return {{"ERR ARG"}, false};
        }
        string action;
        string id;
        if (!journal.undo(registry, action, id)) {
            return {{"ERR EMPTY"}, false};
        }
        return {{"OK UNDO action=" + action + " id=" + id}, false};
    }
    return {{"ERR SYNTAX"}, false};
}
}  // namespace

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens;
        if (!tokenize(line, tokens)) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (tokens.empty()) {
            continue;
        }
        const Dispatch result = handle(tokens, operations, registry, journal);
        for (const string& output : result.lines) {
            cout << output << '\n';
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}
