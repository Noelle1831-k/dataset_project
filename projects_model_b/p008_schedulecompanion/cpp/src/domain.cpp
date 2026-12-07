#include "common.hpp"

namespace engine {

i64 taskScore(const Task &task) {
    const i64 urgency = std::max(static_cast<i64>(0), 50 - task.due) * 4;
    const i64 compact = std::max(static_cast<i64>(0), 60 - task.dur);
    return task.pri * 200 + urgency + compact;
}

i64 Task::score() const {
    return taskScore(*this);
}

std::string Task::band() const {
    if (due <= 0) {
        return "NOW";
    }
    if (due <= 3) {
        return "SOON";
    }
    if (due <= 10) {
        return "NEAR";
    }
    return "LATER";
}

Task Task::clone() const {
    return Task(tid, pri, dur, due, tag);
}

bool taskLess(const Task &left, const Task &right) {
    const i64 leftScore = taskScore(left);
    const i64 rightScore = taskScore(right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    if (left.due != right.due) {
        return left.due < right.due;
    }
    if (left.dur != right.dur) {
        return left.dur < right.dur;
    }
    return left.tid < right.tid;
}

std::string fieldError(const std::string &name, i64 value, i64 lo, i64 hi) {
    if (value < lo || value > hi) {
        return "range " + name;
    }
    return std::string();
}

std::string checkInvariants(const Task &task) {
    const std::string priError = fieldError("pri", task.pri, PRI_MIN, PRI_MAX);
    if (!priError.empty()) {
        return priError;
    }
    const std::string durError = fieldError("dur", task.dur, DUR_MIN, DUR_MAX);
    if (!durError.empty()) {
        return durError;
    }
    const std::string dueError = fieldError("due", task.due, DUE_MIN, DUE_MAX);
    if (!dueError.empty()) {
        return dueError;
    }
    if (task.tid.empty() || task.tid.size() > ID_MAX) {
        return "word id";
    }
    for (std::size_t i = 0; i < task.tid.size(); ++i) {
        const unsigned char ch = static_cast<unsigned char>(task.tid[i]);
        if (ch >= 128 || !std::isalnum(ch)) {
            return "word id";
        }
    }
    if (task.tag.empty() || task.tag.size() > TAG_MAX) {
        return "word tag";
    }
    for (std::size_t i = 0; i < task.tag.size(); ++i) {
        const unsigned char ch = static_cast<unsigned char>(task.tag[i]);
        if (ch >= 128 || !std::isalnum(ch)) {
            return "word tag";
        }
    }
    return std::string();
}

void countBands(const std::vector<Task> &tasks, i64 counts[4]) {
    for (i64 i = 0; i < 4; ++i) {
        counts[i] = 0;
    }
    for (const auto &task : tasks) {
        const std::string band = task.band();
        if (band == "NOW") {
            counts[0] += 1;
        } else if (band == "SOON") {
            counts[1] += 1;
        } else if (band == "NEAR") {
            counts[2] += 1;
        } else {
            counts[3] += 1;
        }
    }
}

}  // namespace engine
