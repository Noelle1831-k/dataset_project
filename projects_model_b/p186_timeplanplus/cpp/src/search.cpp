#include "common.hpp"

#include <algorithm>

namespace engine {

std::vector<std::string> query(const Registry& registry, const Pairs& pairs) {
    if (!has_keys(pairs, {"state", "sort", "limit"},
                  {"state", "sort", "limit"})) {
        return {"ERR SYNTAX"};
    }
    const std::string& state = pairs.at("state");
    const std::string& sort_key = pairs.at("sort");
    const auto limit = parse_bounded_int(pairs.at("limit"), 0, 100);
    const bool state_ok = state == "all" || state == "open" || state == "done";
    const bool sort_ok = sort_key == "deadline" || sort_key == "priority" ||
                         sort_key == "ratio" || sort_key == "id";
    if (!state_ok || !sort_ok || !limit) {
        return {"ERR BAD_ARG"};
    }

    std::vector<const Task*> rows;
    for (const auto& item : registry.tasks) {
        const Task& task = item.second;
        if (state == "all" ||
            (state == "open" && task.status() == Status::OPEN) ||
            (state == "done" && task.status() == Status::DONE)) {
            rows.push_back(&task);
        }
    }

    if (sort_key == "deadline") {
        std::sort(rows.begin(), rows.end(), [](const Task* left, const Task* right) {
            if (left->deadline != right->deadline) {
                return left->deadline < right->deadline;
            }
            if (left->priority != right->priority) {
                return left->priority < right->priority;
            }
            return left->id < right->id;
        });
    } else if (sort_key == "priority") {
        std::sort(rows.begin(), rows.end(), [](const Task* left, const Task* right) {
            if (left->priority != right->priority) {
                return left->priority < right->priority;
            }
            if (left->deadline != right->deadline) {
                return left->deadline < right->deadline;
            }
            return left->id < right->id;
        });
    } else if (sort_key == "ratio") {
        std::sort(rows.begin(), rows.end(), [](const Task* left, const Task* right) {
            const int left_bp = left->ratio_bp();
            const int right_bp = right->ratio_bp();
            if (left_bp != right_bp) {
                return left_bp > right_bp;
            }
            return left->id < right->id;
        });
    } else {
        std::sort(rows.begin(), rows.end(), [](const Task* left, const Task* right) {
            return left->id < right->id;
        });
    }

    std::size_t shown = rows.size();
    if (*limit != 0 && shown > static_cast<std::size_t>(*limit)) {
        shown = static_cast<std::size_t>(*limit);
    }
    std::vector<std::string> lines;
    lines.push_back("RESULT count=" + std::to_string(rows.size()));
    for (std::size_t i = 0; i < shown; ++i) {
        const Task& task = *rows[i];
        lines.push_back("ROW " + task.id + " " + task.title + " p=" +
                        std::to_string(task.priority) + " due=" +
                        std::to_string(task.deadline) + " done=" +
                        std::to_string(task.done) + " est=" +
                        std::to_string(task.estimate) + " bp=" +
                        std::to_string(task.ratio_bp()) + " state=" +
                        status_name(task.status()));
    }
    return lines;
}

}  // namespace engine
