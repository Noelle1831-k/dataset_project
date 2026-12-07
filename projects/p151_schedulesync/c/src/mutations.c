#include "app.h"

static void write_result(char *out, size_t cap, const char *status,
                         const char *action, long long ident) {
    snprintf(out, cap, "%s %s %lld", status, action, ident);
}

void task_add(Store *store, History *history, const AddValues *values,
              char *out, size_t cap) {
    if (store_has(store, values->ident)) {
        snprintf(out, cap, "ERR DUP_ID");
        return;
    }
    Task *task = task_create(values->ident, values->title, values->priority,
                             values->start, values->duration, values->tag);
    if (task == NULL || !store_insert(store, task)) {
        task_free(task);
        snprintf(out, cap, "ERR ARG");
        return;
    }
    history_record(history, "ADD", task->ident, NULL);
    write_result(out, cap, "OK", "ADD", task->ident);
}

void task_update(Store *store, History *history, const UpdateValues *values,
                 char *out, size_t cap) {
    Task *old = store_get(store, values->ident);
    if (old == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return;
    }
    Task *saved = task_clone(old);
    Task *fresh = task_create(values->ident, old->title, values->priority,
                              values->start, values->duration, old->tag);
    if (saved == NULL || fresh == NULL) {
        task_free(saved);
        task_free(fresh);
        snprintf(out, cap, "ERR ARG");
        return;
    }
    store_replace(store, fresh);
    history_record(history, "UPDATE", values->ident, saved);
    task_free(saved);
    write_result(out, cap, "OK", "UPDATE", values->ident);
}

void task_delete(Store *store, History *history, long long ident,
                 char *out, size_t cap) {
    Task *old = store_get(store, ident);
    if (old == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return;
    }
    Task *saved = task_clone(old);
    if (saved == NULL) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    store_remove(store, ident);
    history_record(history, "DEL", ident, saved);
    task_free(saved);
    write_result(out, cap, "OK", "DEL", ident);
}

void task_rollback(Store *store, History *history, char *out, size_t cap) {
    char action[8];
    long long ident = 0;
    if (!history_undo(history, store, action, sizeof(action), &ident)) {
        snprintf(out, cap, "ERR EMPTY");
        return;
    }
    snprintf(out, cap, "OK UNDO %s %lld", action, ident);
}
