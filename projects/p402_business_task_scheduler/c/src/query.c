#include "app.h"

void list_tasks(Store *state, char **tokens, int count) {
    const char *status_filter = "ALL";
    const char *member_filter = "ALL";
    if (count == 3) {
        status_filter = parse_status(tokens[1]);
        if (status_filter == NULL) {
            emit_error("ARG");
            return;
        }
        char word[TITLE_LIMIT + 1];
        upper_word(tokens[2], word, sizeof word);
        if (strcmp(word, "ALL") == 0) {
            member_filter = "ALL";
        } else if (!is_word(tokens[2], TITLE_LIMIT)) {
            emit_error("ARG");
            return;
        } else {
            member_filter = tokens[2];
        }
    } else if (count != 1) {
        emit_error("SYNTAX");
        return;
    }
    int total = 0;
    for (int index = 0; index < state->count; index++) {
        const Task *task = &state->tasks[index];
        if (strcmp(status_filter, "ALL") != 0 && strcmp(status_of(task), status_filter) != 0) {
            continue;
        }
        if (strcmp(member_filter, "ALL") != 0 && strcmp(task->assignee, member_filter) != 0) {
            continue;
        }
        total++;
    }
    printf("LIST %d\n", total);
    for (int index = 0; index < state->count; index++) {
        const Task *task = &state->tasks[index];
        if (strcmp(status_filter, "ALL") != 0 && strcmp(status_of(task), status_filter) != 0) {
            continue;
        }
        if (strcmp(member_filter, "ALL") != 0 && strcmp(task->assignee, member_filter) != 0) {
            continue;
        }
        printf("T %d %s %s %d %d %d %d %s\n", task->id, task->title, task->assignee, task->priority, task->deadline, task->effort, task->progress, status_of(task));
    }
}
