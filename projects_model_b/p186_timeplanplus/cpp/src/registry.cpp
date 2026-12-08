#include "common.hpp"

#include <algorithm>

namespace engine {

void Registry::add_task(const Task& task) {
    tasks[task.id] = task;
}

Task* Registry::get_task(const std::string& task_id) {
    auto found = tasks.find(task_id);
    return found == tasks.end() ? nullptr : &found->second;
}

void Registry::remove_task(const std::string& task_id) {
    tasks.erase(task_id);
    slots.erase(std::remove_if(slots.begin(), slots.end(),
                               [&task_id](const Slot& slot) {
                                   return slot.task_id == task_id;
                               }),
                slots.end());
}

Slot* Registry::overlap(int start, int end) {
    for (Slot& slot : slots) {
        if (start < slot.end() && slot.start < end) {
            return &slot;
        }
    }
    return nullptr;
}

void Registry::add_slot(const Slot& slot) {
    slots.push_back(slot);
}

Habit* Registry::habit(const std::string& habit_id) {
    auto found = habits.find(habit_id);
    return found == habits.end() ? nullptr : &found->second;
}

std::size_t Registry::task_count() const {
    return tasks.size();
}

}  // namespace engine
