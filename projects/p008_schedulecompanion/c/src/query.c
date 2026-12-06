#include "app.h"

int compare_query(const Task *left, const Task *right) {
    if (left->priority != right->priority) {
        return left->priority > right->priority ? -1 : 1;
    }
    if (left->progress != right->progress) {
        return left->progress > right->progress ? -1 : 1;
    }
    return compare_id(left, right);
}

void cmd_query(const Store *store, const TokenList *tokens) {
    Task *matches[MAX_TASKS];
    int count = 0;
    int lo = 0;
    int hi = 0;
    int i;
    if (tokens->count != 4) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_int(tokens->tokens[2], &lo) || !parse_int(tokens->tokens[3], &hi)) {
        printf("ERR BAD_INT\n");
        return;
    }
    if (!is_status_name(tokens->tokens[1])) {
        printf("ERR STATUS\n");
        return;
    }
    for (i = 0; i < store->count; i++) {
        const Task *task = &store->tasks[i];
        if (strcmp(status_name(task_status(task)), tokens->tokens[1]) == 0 &&
            task->progress >= lo && task->progress <= hi) {
            matches[count] = (Task *)task;
            count++;
        }
    }
    sort_tasks(matches, count, compare_query);
    printf("QUERY %d\n", count);
    for (i = 0; i < count; i++) {
        printf("Q %d %d %d %s\n", matches[i]->id, matches[i]->priority, matches[i]->progress,
               matches[i]->title);
    }
}
