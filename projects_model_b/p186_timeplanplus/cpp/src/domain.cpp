#include "common.hpp"

namespace engine {

Status Task::status() const {
    return done >= estimate ? Status::DONE : Status::OPEN;
}

int Task::ratio_bp() const {
    if (estimate <= 0 || done >= estimate) {
        return 10000;
    }
    return static_cast<int>(done * 10000 / estimate);
}

void Habit::record(HabitAction action) {
    if (action == HabitAction::CHECK) {
        ++checks;
        ++streak;
        if (streak > best) {
            best = streak;
        }
    } else {
        streak = 0;
    }
}

int Slot::end() const {
    return start + minutes;
}

const char* status_name(Status status) {
    return status == Status::DONE ? "DONE" : "OPEN";
}

Task make_task(const std::string& id, const std::string& title,
               int priority, int estimate, int deadline) {
    Task task;
    task.id = id;
    task.title = title;
    task.priority = priority;
    task.estimate = estimate;
    task.deadline = deadline;
    task.done = 0;
    return task;
}

Slot make_slot(const std::string& task_id, int start, int minutes) {
    Slot slot;
    slot.task_id = task_id;
    slot.start = start;
    slot.minutes = minutes;
    return slot;
}

}  // namespace engine
