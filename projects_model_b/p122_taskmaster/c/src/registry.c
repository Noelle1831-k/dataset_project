#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(Registry));
    registry->next_id = 1;
}

int reg_size(const Registry *registry) {
    return registry->count;
}

int reg_find(const Registry *registry, int64_t task_id) {
    int low = 0;
    int high = registry->count - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (registry->tasks[mid].id == task_id) return mid;
        if (registry->tasks[mid].id < task_id) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

StatusCode reg_insert(Registry *registry, const Task *task) {
    if (registry->count >= TM_MAX_TASKS) return ST_LIMIT;
    int position = 0;
    while (position < registry->count && registry->tasks[position].id < task->id) {
        position += 1;
    }
    if (position < registry->count && registry->tasks[position].id == task->id) return ST_LIMIT;
    for (int index = registry->count; index > position; index -= 1) {
        registry->tasks[index] = registry->tasks[index - 1];
    }
    registry->tasks[position] = *task;
    registry->count += 1;
    return ST_OK;
}

StatusCode reg_get(Registry *registry, int64_t task_id, Task **out) {
    int position = reg_find(registry, task_id);
    if (position < 0) return ST_NOT_FOUND;
    *out = &registry->tasks[position];
    return ST_OK;
}

StatusCode reg_remove(Registry *registry, int64_t task_id) {
    int position = reg_find(registry, task_id);
    if (position < 0) return ST_NOT_FOUND;
    for (int index = position; index + 1 < registry->count; index += 1) {
        registry->tasks[index] = registry->tasks[index + 1];
    }
    registry->count -= 1;
    return ST_OK;
}

void reg_counts(const Registry *registry, int *total, int *pending, int *done,
                int64_t *duration) {
    *total = registry->count;
    *done = 0;
    *duration = 0;
    for (int index = 0; index < registry->count; index += 1) {
        *duration += registry->tasks[index].duration;
        if (strcmp(registry->tasks[index].status, "done") == 0) *done += 1;
    }
    *pending = *total - *done;
}

StatusCode reg_encode(const Registry *registry, char *out, size_t capacity) {
    int written = snprintf(out, capacity, "%" PRId64, registry->next_id);
    if (written < 0 || (size_t)written >= capacity) return ST_LIMIT;
    size_t used = (size_t)written;
    for (int index = 0; index < registry->count; index += 1) {
        char record[256];
        if (dom_encode(&registry->tasks[index], record, sizeof(record)) != ST_OK) return ST_LIMIT;
        size_t need = strlen(record) + 2;
        if (used + need > capacity) return ST_LIMIT;
        out[used++] = '\n';
        memcpy(out + used, record, strlen(record));
        used += strlen(record);
        out[used] = '\0';
    }
    return ST_OK;
}

StatusCode reg_restore(Registry *registry, const char *blob) {
    size_t length = strlen(blob);
    char *copy = (char *)malloc(length + 1);
    if (copy == NULL) return ST_LIMIT;
    memcpy(copy, blob, length + 1);
    reg_init(registry);
    char *line = copy;
    char *newline = strchr(line, '\n');
    if (newline != NULL) *newline = '\0';
    registry->next_id = strtoll(line, NULL, 10);
    line = newline == NULL ? NULL : newline + 1;
    while (line != NULL && *line != '\0') {
        newline = strchr(line, '\n');
        if (newline != NULL) *newline = '\0';
        Task task;
        if (dom_decode(line, &task) != ST_OK) {
            free(copy);
            return ST_SYNTAX;
        }
        if (reg_insert(registry, &task) != ST_OK) {
            free(copy);
            return ST_SYNTAX;
        }
        line = newline == NULL ? NULL : newline + 1;
    }
    free(copy);
    return ST_OK;
}
