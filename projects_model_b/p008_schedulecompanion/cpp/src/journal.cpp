#include "common.hpp"

namespace engine {

JournalLog::JournalLog() : entries_() {}

std::size_t JournalLog::depth() const {
    return entries_.size();
}

void JournalLog::record(const std::vector<Task> &tasks, i64 revision) {
    std::vector<Task> copies;
    copies.reserve(tasks.size());
    for (const auto &task : tasks) {
        copies.push_back(task.clone());
    }
    entries_.push_back(std::make_pair(copies, revision));
    while (entries_.size() > LIMIT) {
        entries_.pop_front();
    }
}

bool JournalLog::rollback(std::size_t steps, std::vector<Task> *out, i64 *revision) {
    if (steps < 1 || steps > entries_.size()) {
        return false;
    }
    const std::size_t index = entries_.size() - steps;
    std::vector<Task> target;
    target.reserve(entries_[index].first.size());
    for (const auto &task : entries_[index].first) {
        target.push_back(task.clone());
    }
    const i64 targetRevision = entries_[index].second;
    entries_.erase(entries_.begin() + static_cast<std::ptrdiff_t>(index), entries_.end());
    if (out != NULL) {
        *out = target;
    }
    if (revision != NULL) {
        *revision = targetRevision;
    }
    return true;
}

std::vector<std::pair<std::size_t, i64> > JournalLog::replayed() const {
    std::vector<std::pair<std::size_t, i64> > view;
    for (const auto &entry : entries_) {
        view.push_back(std::make_pair(entry.first.size(), entry.second));
    }
    return view;
}

void JournalLog::clear() {
    entries_.clear();
}

}  // namespace engine
