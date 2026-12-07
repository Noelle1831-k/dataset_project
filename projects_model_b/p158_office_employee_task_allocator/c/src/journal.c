#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

void jrn_record(Journal *journal, Record *record, JournalKind kind) {
    (void)journal;
    (void)memset(record, 0, sizeof *record);
    record->kind = kind;
    record->state = TASK_OPEN;
}

void jrn_push(Journal *journal, const Record *record) {
    if (journal->count >= MAX_JOURNAL) {
        (void)memmove(&journal->items[0], &journal->items[1],
                      sizeof(Record) * (size_t)(MAX_JOURNAL - 1));
        journal->count = MAX_JOURNAL - 1;
    }
    journal->items[journal->count] = *record;
    journal->count += 1;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

static void replay(Registry *reg, const Record *record) {
    switch (record->kind) {
        case JR_ADD_EMP:
            reg_drop_emp(reg, record->ident);
            break;
        case JR_ADD_TASK:
            reg_drop_task(reg, record->ident);
            break;
        case JR_BIND: {
            Task *task = reg_get_task(reg, record->task);
            Employee *employee = reg_get_emp(reg, record->emp);
            if (task != NULL && employee != NULL) {
                task->progress = record->progress;
                dom_release(employee, task);
            }
            break;
        }
        case JR_PROGRESS: {
            Task *task = reg_get_task(reg, record->task);
            if (task == NULL) {
                break;
            }
            if (record->freed != 0 && record->emp[0] != '\0') {
                Employee *owner = reg_get_emp(reg, record->emp);
                if (owner != NULL) {
                    owner->load += record->freed;
                }
            }
            task->progress = record->progress;
            task->state = record->state;
            break;
        }
        case JR_DEL_EMP: {
            Employee employee = dom_make_employee(record->ident, record->name,
                                                  record->skill, record->capacity);
            employee.load = record->load;
            employee.tasks = record->tasks;
            reg_restore_emp(reg, &employee);
            break;
        }
        case JR_DEL_TASK: {
            Task task = dom_make_task(record->ident, record->title, record->skill,
                                      record->effort, record->priority);
            if (record->owner[0] != '\0') {
                (void)strcpy(task.owner, record->owner);
            }
            task.progress = record->progress;
            task.state = record->state;
            reg_restore_task(reg, &task);
            if (task.owner[0] != '\0' && task.state == TASK_COMPLETE) {
                Employee *owner = reg_get_emp(reg, task.owner);
                if (owner != NULL) {
                    owner->tasks += 1;
                }
            }
            break;
        }
    }
}

int64_t jrn_rollback(Registry *reg, Journal *journal, int64_t count) {
    int64_t undone = 0;
    while (undone < count && journal->count > 0) {
        journal->count -= 1;
        const Record *record = &journal->items[journal->count];
        replay(reg, record);
        undone += 1;
    }
    return undone;
}
