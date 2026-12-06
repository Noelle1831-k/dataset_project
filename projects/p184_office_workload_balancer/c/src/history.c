#include "app.h"

void record_emp_add(Store *state, const Employee *emp) {
    UndoRecord record;
    memset(&record, 0, sizeof(UndoRecord));
    record.kind = UNDO_DEL_EMP;
    record.emp = *emp;
    push_history(state, &record);
}

void record_task_add(Store *state, const Task *task) {
    UndoRecord record;
    memset(&record, 0, sizeof(UndoRecord));
    record.kind = UNDO_DEL_TASK;
    copy_task(task, &record.task);
    push_history(state, &record);
}

void record_task_change(Store *state, const Task *task) {
    UndoRecord record;
    memset(&record, 0, sizeof(UndoRecord));
    record.kind = UNDO_RESTORE_TASK;
    copy_task(task, &record.task);
    push_history(state, &record);
}

void record_task_delete(Store *state, const Task *task) {
    UndoRecord record;
    memset(&record, 0, sizeof(UndoRecord));
    record.kind = UNDO_RESTORE_TASK;
    copy_task(task, &record.task);
    push_history(state, &record);
}

void undo_last(Store *state, Response *response) {
    if (state->history_count == 0) {
        response_error(response, "EMPTY");
        return;
    }
    state->history_count--;
    UndoRecord record = state->history[state->history_count];
    if (record.kind == UNDO_DEL_EMP) {
        if (find_emp(state, record.emp.id) >= 0) {
            remove_emp(state, record.emp.id);
        }
    } else if (record.kind == UNDO_DEL_TASK) {
        if (find_task(state, record.task.id) >= 0) {
            remove_task(state, record.task.id);
        }
    } else if (record.kind == UNDO_RESTORE_TASK) {
        int index = find_task(state, record.task.id);
        if (index >= 0) {
            state->tasks[index] = record.task;
        } else {
            insert_task(state, &record.task);
        }
    }
    response_add(response, "OK UNDO");
}
