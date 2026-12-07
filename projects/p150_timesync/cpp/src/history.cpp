// Undo stack storing inverse actions for every state transition.

#include "app.hpp"

using namespace std;

namespace ts {

History::History() : undo_count(0) {
}

bool History::can_undo() const {
    return !records.empty();
}

void History::record_add(int tid) {
    Record record;
    record.op = 0;
    record.tid = tid;
    records.push_back(record);
}

void History::record_update(const Task &old_task) {
    Record record;
    record.op = 1;
    record.tid = old_task.tid;
    record.task = old_task;
    records.push_back(record);
}

void History::record_delete(const Task &task) {
    Record record;
    record.op = 1;
    record.tid = task.tid;
    record.task = task;
    records.push_back(record);
}

bool History::undo(Store &st) {
    if (records.empty()) {
        return false;
    }
    Record record = records.back();
    records.pop_back();
    if (record.op == 0) {
        st.remove(record.tid, NULL);
    } else {
        st.insert(record.task);
    }
    undo_count += 1;
    return true;
}

}
