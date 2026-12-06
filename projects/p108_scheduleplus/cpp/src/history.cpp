#include "app.hpp"

void HistoryStack::push(const std::string &op, const Task &task) {
    HistoryRecord rec;
    rec.op = op;
    rec.task = task;
    records.push_back(rec);
}

bool HistoryStack::empty() const {
    return records.empty();
}

HistoryRecord HistoryStack::pop() {
    HistoryRecord rec;
    rec.op = "";
    rec.task.id = "";
    rec.task.title = "";
    rec.task.priority = 0;
    rec.task.start = 0;
    rec.task.duration = 0;
    if (records.empty()) {
        return rec;
    }
    rec = records.back();
    records.pop_back();
    return rec;
}
