#include "app.hpp"

#include <iostream>

namespace {

std::string success_line(Store &store, const std::string &verb,
                         const std::vector<std::string> &args) {
    if (verb == "SCHED") {
        const Task *task = store.find(args[0]);
        return "OK SCHED " + args[0] + " " + std::to_string(task->start);
    }
    return "OK " + verb + " " + args[0];
}

std::vector<std::string> dispatch(Store &store, History &history,
                                  const std::vector<std::string> &tokens) {
    const std::string &verb = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    std::string error;
    bool mutating = true;
    std::vector<Task> before;
    if (verb == "ADD") {
        before = store.snapshot();
        error = do_add(store, args);
    } else if (verb == "UPD") {
        before = store.snapshot();
        error = do_update(store, args);
    } else if (verb == "DEL") {
        before = store.snapshot();
        error = do_delete(store, args);
    } else if (verb == "SCHED") {
        before = store.snapshot();
        error = do_schedule(store, args);
    } else {
        mutating = false;
    }
    if (mutating) {
        if (!error.empty()) {
            return {"ERR " + error};
        }
        history.record(before);
        return {success_line(store, verb, args)};
    }
    if (verb == "LIST") {
        return render_list(store, args);
    }
    if (verb == "TOP") {
        return render_top(store, args);
    }
    if (verb == "STATS") {
        if (!args.empty()) {
            return {"ERR ARGS"};
        }
        return render_stats(store);
    }
    if (verb == "UNDO") {
        if (!args.empty()) {
            return {"ERR ARGS"};
        }
        if (!history.undo(store)) {
            return {"ERR EMPTY"};
        }
        return {"OK UNDO"};
    }
    return {"ERR CMD"};
}

}  // namespace

int main() {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> lines = dispatch(store, history, tokens);
        for (std::size_t i = 0; i < lines.size(); i += 1) {
            std::cout << lines[i] << "\n";
        }
    }
    return 0;
}
