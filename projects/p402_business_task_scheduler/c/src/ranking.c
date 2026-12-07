#include "app.h"

int compare_tasks(const void *left, const void *right) {
    const Task *first = (const Task *)left;
    const Task *second = (const Task *)right;
    if (first->priority != second->priority) {
        return first->priority < second->priority ? -1 : 1;
    }
    if (first->deadline != second->deadline) {
        return first->deadline < second->deadline ? -1 : 1;
    }
    if (first->id != second->id) {
        return first->id < second->id ? -1 : 1;
    }
    return 0;
}

int collect_candidates(Store *state, const char *member_filter, Task *pool) {
    int total = 0;
    for (int index = 0; index < state->count; index++) {
        const Task *task = &state->tasks[index];
        if (strcmp(status_of(task), "DONE") == 0) {
            continue;
        }
        if (strcmp(member_filter, "ALL") != 0 && strcmp(task->assignee, member_filter) != 0) {
            continue;
        }
        pool[total] = *task;
        total++;
    }
    return total;
}

int score_of(const Task *task) {
    return (6 - task->priority) * 1000 - task->deadline;
}

void rank_tasks(Store *state, char **tokens, int count) {
    if (count != 3) {
        emit_error("SYNTAX");
        return;
    }
    int limit = 0;
    const char *error = parse_domain(tokens[1], 1, 1000, &limit);
    if (error != NULL) {
        emit_error(error);
        return;
    }
    char word[TITLE_LIMIT + 1];
    upper_word(tokens[2], word, sizeof word);
    const char *member = tokens[2];
    if (strcmp(word, "ALL") == 0) {
        member = "ALL";
    } else if (!is_word(tokens[2], TITLE_LIMIT)) {
        emit_error("ARG");
        return;
    }
    static Task pool[MAX_TASKS];
    int total = collect_candidates(state, member, pool);
    qsort(pool, (size_t)total, sizeof(Task), compare_tasks);
    int take = total < limit ? total : limit;
    printf("RANK %d\n", take);
    for (int position = 0; position < take; position++) {
        printf("R %d %d %d\n", position + 1, pool[position].id, score_of(&pool[position]));
    }
}
