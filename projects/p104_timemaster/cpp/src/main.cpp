#include "app.hpp"

std::vector<std::string> errLines(const std::string &code) {
    std::vector<std::string> lines;
    lines.push_back("ERR " + code);
    return lines;
}

std::vector<std::string> dispatch(Store &db, const std::vector<std::string> &tokens) {
    const std::string &cmd = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "ADD") {
        std::string problem = addTask(db, args);
        if (!problem.empty()) {
            return errLines(problem);
        }
        std::vector<std::string> lines;
        lines.push_back("OK ADDED " + args[0] + " " + std::to_string(taskCount(db)));
        return lines;
    }
    if (cmd == "UPDATE") {
        std::string problem = updateTask(db, args);
        if (!problem.empty()) {
            return errLines(problem);
        }
        std::vector<std::string> lines;
        lines.push_back("OK UPDATED " + args[0] + " " + std::to_string(taskCount(db)));
        return lines;
    }
    if (cmd == "DEL") {
        std::string problem = deleteTask(db, args);
        if (!problem.empty()) {
            return errLines(problem);
        }
        std::vector<std::string> lines;
        lines.push_back("OK DELETED " + args[0] + " " + std::to_string(taskCount(db)));
        return lines;
    }
    if (cmd == "LIST") {
        if (args.size() != 1) {
            return errLines("ARGS");
        }
        int minimum = 0;
        if (!parseRanged(args[0], 1, 5, minimum)) {
            return errLines("RANGE");
        }
        std::vector<Task> picked;
        filterTasks(db, minimum, picked);
        std::vector<std::string> lines;
        lines.push_back("LIST " + std::to_string(picked.size()));
        for (std::size_t i = 0; i < picked.size(); ++i) {
            std::string row = "TASK " + picked[i].id + " " + std::to_string(picked[i].priority);
            row += " " + std::to_string(picked[i].duration) + " " + std::to_string(picked[i].slot);
            row += " " + picked[i].name;
            lines.push_back(row);
        }
        return lines;
    }
    if (cmd == "SCHEDULE") {
        if (!args.empty()) {
            return errLines("ARGS");
        }
        std::vector<ScheduleItem> items;
        int makespan = 0;
        plan(db, items, makespan);
        std::vector<std::string> lines;
        lines.push_back("SCHEDULE " + std::to_string(items.size()) + " " + std::to_string(makespan));
        for (std::size_t i = 0; i < items.size(); ++i) {
            std::string row = "ITEM " + items[i].id + " " + std::to_string(items[i].start);
            row += " " + std::to_string(items[i].end);
            lines.push_back(row);
        }
        return lines;
    }
    if (cmd == "TOP") {
        if (args.size() != 1) {
            return errLines("ARGS");
        }
        int limit = 0;
        if (!parseRanged(args[0], 1, 64, limit)) {
            return errLines("RANGE");
        }
        std::vector<Task> rows;
        topK(db, limit, rows);
        std::vector<std::string> lines;
        lines.push_back("TOP " + std::to_string(rows.size()));
        for (std::size_t i = 0; i < rows.size(); ++i) {
            std::string row = "RANK " + std::to_string(static_cast<int>(i) + 1);
            row += " " + rows[i].id + " " + std::to_string(rows[i].priority);
            row += " " + std::to_string(rows[i].duration);
            lines.push_back(row);
        }
        return lines;
    }
    if (cmd == "UNDO") {
        if (args.size() != 1) {
            return errLines("ARGS");
        }
        long long count = 0;
        if (!parseIntStrict(args[0], count)) {
            return errLines("RANGE");
        }
        UndoResult result = undo(db, static_cast<int>(count));
        if (!result.problem.empty()) {
            return errLines(result.problem);
        }
        std::vector<std::string> lines;
        std::string row = "OK UNDO " + std::to_string(result.done) + " " + std::to_string(taskCount(db));
        lines.push_back(row);
        return lines;
    }
    if (cmd == "STATS") {
        if (!args.empty()) {
            return errLines("ARGS");
        }
        return statsLines(db);
    }
    return errLines("UNKNOWN");
}

int run(std::istream &in) {
    Store db = makeStore();
    std::string raw;
    while (std::getline(in, raw)) {
        std::string line = trimText(raw);
        if (line.empty()) {
            continue;
        }
        std::vector<std::string> tokens;
        splitTokens(line, tokens);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> out = dispatch(db, tokens);
        for (std::size_t i = 0; i < out.size(); ++i) {
            std::cout << out[i] << "\n";
        }
    }
    return 0;
}

int main() {
    return run(std::cin);
}
