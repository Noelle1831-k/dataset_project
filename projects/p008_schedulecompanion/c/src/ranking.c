#include "app.h"

int compare_id(const Task *left, const Task *right) {
    if (left->id != right->id) {
        return left->id < right->id ? -1 : 1;
    }
    return 0;
}

int recommend_score(const Task *task) {
    int bonus = task->duration <= 60 ? 50 : 0;
    return task->priority * 1000 + (100 - task->progress) * 5 + bonus;
}

int compare_recommend(const Task *left, const Task *right) {
    int left_score = recommend_score(left);
    int right_score = recommend_score(right);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    if (left->duration != right->duration) {
        return left->duration < right->duration ? -1 : 1;
    }
    return compare_id(left, right);
}

void sort_tasks(Task **items, int count, int (*compare)(const Task *left, const Task *right)) {
    int i = 1;
    while (i < count) {
        Task *key = items[i];
        int j = i - 1;
        while (j >= 0 && compare(items[j], key) > 0) {
            items[j + 1] = items[j];
            j--;
        }
        items[j + 1] = key;
        i++;
    }
}

void cmd_recommend(const Store *store, const TokenList *tokens) {
    Task *ordered[MAX_TASKS];
    int count;
    int limit;
    int k = 0;
    int i;
    if (tokens->count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_int(tokens->tokens[1], &k) || k < 0) {
        printf("ERR BAD_INT\n");
        return;
    }
    for (i = 0; i < store->count; i++) {
        ordered[i] = &store->tasks[i];
    }
    count = store->count;
    sort_tasks(ordered, count, compare_recommend);
    limit = k < count ? k : count;
    printf("RECOMMEND %d\n", limit);
    for (i = 0; i < limit; i++) {
        printf("REC %d %d %d %s\n", i + 1, ordered[i]->id, recommend_score(ordered[i]),
               ordered[i]->title);
    }
}
