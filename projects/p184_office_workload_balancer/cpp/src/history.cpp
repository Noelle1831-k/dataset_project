#include "app.hpp"

namespace history {

void recordEmpAdd(Store &state, const Employee &emp) {
    UndoRecord record{};
    record.kind = UNDO_DEL_EMP;
    record.emp = emp;
    store::pushHistory(state, record);
}

void recordTaskAdd(Store &state, const Task &task) {
    UndoRecord record{};
    record.kind = UNDO_DEL_TASK;
    record.task = store::cloneTask(task);
    store::pushHistory(state, record);
}

void recordTaskChange(Store &state, const Task &task) {
    UndoRecord record{};
    record.kind = UNDO_RESTORE_TASK;
    record.task = store::cloneTask(task);
    store::pushHistory(state, record);
}

void recordTaskDelete(Store &state, const Task &task) {
    UndoRecord record{};
    record.kind = UNDO_RESTORE_TASK;
    record.task = store::cloneTask(task);
    store::pushHistory(state, record);
}

std::vector<std::string> undoLast(Store &state) {
    if (state.history.empty()) {
        return {"ERR EMPTY"};
    }
    UndoRecord record = state.history.back();
    state.history.pop_back();
    if (record.kind == UNDO_DEL_EMP) {
        if (store::findEmp(state, record.emp.id) >= 0) {
            store::removeEmp(state, record.emp.id);
        }
    } else if (record.kind == UNDO_DEL_TASK) {
        if (store::findTask(state, record.task.id) >= 0) {
            store::removeTask(state, record.task.id);
        }
    } else if (record.kind == UNDO_RESTORE_TASK) {
        int index = store::findTask(state, record.task.id);
        if (index >= 0) {
            state.tasks[index] = store::cloneTask(record.task);
        } else {
            store::insertTask(state, store::cloneTask(record.task));
        }
    }
    return {"OK UNDO"};
}

}
