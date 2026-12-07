#include "app.hpp"

#include <string>
#include <vector>

AppState newState() {
    AppState state;
    return state;
}

std::string taskStatus(const Task &task) {
    if (task.done >= task.dur) {
        return "DONE";
    }
    return "OPEN";
}

int remaining(const Task &task) {
    const int left = task.dur - task.done;
    if (left < 0) {
        return 0;
    }
    return left;
}

Task *findTask(AppState &state, const std::string &id) {
    for (std::size_t index = 0; index < state.tasks.size(); ++index) {
        if (state.tasks[index].id == id) {
            return &state.tasks[index];
        }
    }
    return nullptr;
}

Habit &habitEntry(AppState &state, const std::string &name) {
    for (std::size_t index = 0; index < state.habits.size(); ++index) {
        if (state.habits[index].name == name) {
            return state.habits[index];
        }
    }
    Habit entry;
    entry.name = name;
    entry.count = 0;
    entry.streak = 0;
    entry.best = 0;
    state.habits.push_back(entry);
    return state.habits.back();
}

Snapshot cloneSnapshot(const AppState &state) {
    Snapshot snapshot;
    snapshot.tasks = state.tasks;
    snapshot.habits = state.habits;
    return snapshot;
}

void restoreSnapshot(AppState &state, const Snapshot &snapshot) {
    state.tasks = snapshot.tasks;
    state.habits = snapshot.habits;
}
