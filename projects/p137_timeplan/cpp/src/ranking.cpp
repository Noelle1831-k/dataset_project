#include "app.hpp"

#include <cstddef>

bool comesBefore(const Task &left, const Task &right) {
    if (left.priority != right.priority) {
        return left.priority > right.priority;
    }
    if (left.deadline != right.deadline) {
        return left.deadline < right.deadline;
    }
    if (left.duration != right.duration) {
        return left.duration < right.duration;
    }
    return left.id < right.id;
}

std::vector<Task> mergeRuns(const std::vector<Task> &left, const std::vector<Task> &right) {
    std::vector<Task> result;
    std::size_t i = 0;
    std::size_t j = 0;
    while (i < left.size() && j < right.size()) {
        if (comesBefore(left[i], right[j])) {
            result.push_back(left[i]);
            i += 1;
        } else {
            result.push_back(right[j]);
            j += 1;
        }
    }
    while (i < left.size()) {
        result.push_back(left[i]);
        i += 1;
    }
    while (j < right.size()) {
        result.push_back(right[j]);
        j += 1;
    }
    return result;
}

std::vector<Task> mergeSort(const std::vector<Task> &items) {
    if (items.size() <= 1) {
        return items;
    }
    std::size_t middle = items.size() / 2;
    std::vector<Task> left(items.begin(), items.begin() + static_cast<long>(middle));
    std::vector<Task> right(items.begin() + static_cast<long>(middle), items.end());
    std::vector<Task> sortedLeft = mergeSort(left);
    std::vector<Task> sortedRight = mergeSort(right);
    return mergeRuns(sortedLeft, sortedRight);
}

std::vector<Task> scheduleOrder(const Store &store) {
    std::vector<Task> eligible;
    for (std::size_t index = 0; index < store.tasks.size(); index += 1) {
        if (!store.tasks[index].done) {
            eligible.push_back(store.tasks[index]);
        }
    }
    return mergeSort(eligible);
}
