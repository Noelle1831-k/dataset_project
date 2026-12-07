#include "app.hpp"

#include <algorithm>

std::string statsCommand(Store &store, const std::vector<std::string> &parts) {
    if (parts.size() != 1) {
        return "ERR ARGS";
    }
    int total = store.count();
    int pending = 0;
    int active = 0;
    int done = 0;
    int total_duration = 0;
    int done_duration = 0;
    int priority_sum = 0;
    int priority_max = 0;
    int earliest = 0;
    bool has_earliest = false;
    std::vector<int> durations;
    for (Task *task : store.ordered()) {
        std::string status = task->status();
        if (status == "PENDING") {
            pending += 1;
        } else if (status == "ACTIVE") {
            active += 1;
        } else {
            done += 1;
        }
        total_duration += task->duration;
        if (status == "DONE") {
            done_duration += task->duration;
        }
        priority_sum += task->priority;
        if (task->priority > priority_max) {
            priority_max = task->priority;
        }
        durations.push_back(task->duration);
        if (status != "DONE" && (!has_earliest || task->deadline < earliest)) {
            earliest = task->deadline;
            has_earliest = true;
        }
    }
    int average = total == 0 ? 0 : priority_sum / total;
    int completion = total == 0 ? 0 : done * 10000 / total;
    std::sort(durations.begin(), durations.end());
    int median = total == 0 ? 0 : durations[(total - 1) / 2];
    int remaining = total_duration - done_duration;
    return "STATS " + std::to_string(total) + " " + std::to_string(pending) +
           " " + std::to_string(active) + " " + std::to_string(done) +
           "\nPRIORITY " + std::to_string(priority_sum) + " " +
           std::to_string(average) + " " + std::to_string(priority_max) +
           "\nDURATION " + std::to_string(total_duration) + " " +
           std::to_string(done_duration) + " " + std::to_string(remaining) +
           "\nCOMPLETION " + std::to_string(completion) +
           "\nMEDIAN " + std::to_string(median) +
           "\nEARLIEST " + std::to_string(earliest);
}
