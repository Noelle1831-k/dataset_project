#include "app.hpp"

namespace analytics {

Stats summarize(const Store &state) {
    Stats data{};
    data.emps = static_cast<int>(state.emps.size());
    data.tasks = static_cast<int>(state.tasks.size());
    for (std::size_t index = 0; index < state.tasks.size(); index++) {
        const Task &task = state.tasks[index];
        if (task.status == "active") {
            data.active += 1;
            data.effort += task.effort;
        } else if (task.status == "done") {
            data.done += 1;
        } else {
            data.pending += 1;
        }
    }
    for (std::size_t index = 0; index < state.emps.size(); index++) {
        ll load = store::empLoad(state, state.emps[index].id);
        if (load > data.maxLoad) {
            data.maxLoad = load;
        }
    }
    if (data.active > 0) {
        data.mean = data.effort / data.active;
    }
    return data;
}

std::vector<std::string> cmdStats(const Store &state, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return {"ERR SYNTAX"};
    }
    Stats data = summarize(state);
    std::string line = "STATS EMP=" + std::to_string(data.emps) +
                       " TASKS=" + std::to_string(data.tasks) +
                       " ACTIVE=" + std::to_string(data.active) +
                       " DONE=" + std::to_string(data.done) +
                       " PENDING=" + std::to_string(data.pending) +
                       " EFFORT=" + std::to_string(data.effort) +
                       " MEAN=" + std::to_string(data.mean) +
                       " MAX=" + std::to_string(data.maxLoad);
    return {line};
}

}
