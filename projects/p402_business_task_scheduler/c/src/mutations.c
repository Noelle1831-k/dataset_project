#include "app.h"

void apply_add(Store *state, char **tokens, int count) {
    if (count != 7) {
        emit_error("SYNTAX");
        return;
    }
    int task_id = 0;
    int priority = 0;
    int deadline = 0;
    int effort = 0;
    const char *error = parse_domain(tokens[1], 1, ID_HIGH, &task_id);
    if (error != NULL) {
        emit_error(error);
        return;
    }
    if (!is_word(tokens[2], TITLE_LIMIT) || !is_word(tokens[3], TITLE_LIMIT)) {
        emit_error("ARG");
        return;
    }
    error = parse_domain(tokens[4], 1, 5, &priority);
    if (error != NULL) {
        emit_error(error);
        return;
    }
    error = parse_domain(tokens[5], 0, 100000, &deadline);
    if (error != NULL) {
        emit_error(error);
        return;
    }
    error = parse_domain(tokens[6], 1, 10000, &effort);
    if (error != NULL) {
        emit_error(error);
        return;
    }
    if (find_task(state, task_id) != NULL) {
        emit_error("EXISTS");
        return;
    }
    if (state->count >= MAX_TASKS) {
        emit_error("CAPACITY");
        return;
    }
    Task task;
    make_task(&task, task_id, tokens[2], tokens[3], priority, deadline, effort);
    insert_task(state, &task);
    record_event(state, "ADD", task_id, NULL);
    printf("OK ADD %d\n", task_id);
}

void apply_update(Store *state, char **tokens, int count) {
    if (count != 5) {
        emit_error("SYNTAX");
        return;
    }
    int task_id = 0;
    int priority = 0;
    int deadline = 0;
    int effort = 0;
    const char *error = parse_domain(tokens[1], 1, ID_HIGH, &task_id);
    if (error != NULL) {
        emit_error(error);
        return;
    }
    error = parse_domain(tokens[2], 1, 5, &priority);
    if (error != NULL) {
        emit_error(error);
        return;
    }
    error = parse_domain(tokens[3], 0, 100000, &deadline);
    if (error != NULL) {
        emit_error(error);
        return;
    }
    error = parse_domain(tokens[4], 1, 10000, &effort);
    if (error != NULL) {
        emit_error(error);
        return;
    }
    Task *task = find_task(state, task_id);
    if (task == NULL) {
        emit_error("NOTFOUND");
        return;
    }
    record_event(state, "UPDATE", task_id, task);
    task->priority = priority;
    task->deadline = deadline;
    task->effort = effort;
    printf("OK UPDATE %d\n", task_id);
}

void apply_assign(Store *state, char **tokens, int count) {
    if (count != 3) {
        emit_error("SYNTAX");
        return;
    }
    int task_id = 0;
    const char *error = parse_domain(tokens[1], 1, ID_HIGH, &task_id);
    if (error != NULL) {
        emit_error(error);
        return;
    }
    if (!is_word(tokens[2], TITLE_LIMIT)) {
        emit_error("ARG");
        return;
    }
    Task *task = find_task(state, task_id);
    if (task == NULL) {
        emit_error("NOTFOUND");
        return;
    }
    record_event(state, "ASSIGN", task_id, task);
    snprintf(task->assignee, sizeof task->assignee, "%s", tokens[2]);
    printf("OK ASSIGN %d\n", task_id);
}

void apply_progress(Store *state, char **tokens, int count) {
    if (count != 3) {
        emit_error("SYNTAX");
        return;
    }
    int task_id = 0;
    int percent = 0;
    const char *error = parse_domain(tokens[1], 1, ID_HIGH, &task_id);
    if (error != NULL) {
        emit_error(error);
        return;
    }
    error = parse_domain(tokens[2], 0, 100, &percent);
    if (error != NULL) {
        emit_error(error);
        return;
    }
    Task *task = find_task(state, task_id);
    if (task == NULL) {
        emit_error("NOTFOUND");
        return;
    }
    record_event(state, "PROGRESS", task_id, task);
    task->progress = percent;
    printf("OK PROGRESS %d\n", task_id);
}

void apply_del(Store *state, char **tokens, int count) {
    if (count != 2) {
        emit_error("SYNTAX");
        return;
    }
    int task_id = 0;
    const char *error = parse_domain(tokens[1], 1, ID_HIGH, &task_id);
    if (error != NULL) {
        emit_error(error);
        return;
    }
    int index = find_index(state, task_id);
    if (index < 0) {
        emit_error("NOTFOUND");
        return;
    }
    Task task = remove_at(state, index);
    record_event(state, "DEL", task_id, &task);
    printf("OK DEL %d\n", task_id);
}
