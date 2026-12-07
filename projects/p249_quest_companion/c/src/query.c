#include "app.h"

static int compare_ids(const void *left, const void *right) {
    const Quest *a = *(Quest *const *)left;
    const Quest *b = *(Quest *const *)right;
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

static int selected(const Quest *quest, const char *mode, const char *category) {
    const char *status = quest_status(quest);
    if (strcmp(mode, "OPEN") == 0 && strcmp(status, "OPEN") != 0) {
        return 0;
    }
    if (strcmp(mode, "DONE") == 0 && strcmp(status, "DONE") != 0) {
        return 0;
    }
    if (strcmp(mode, "CAT") == 0 && strcmp(quest->category, category) != 0) {
        return 0;
    }
    return 1;
}

static void print_quest_line(const Quest *quest) {
    int done = 0;
    int total = 0;
    objective_counts(quest, &done, &total);
    printf("Q %d %s %d %d %d %s %d/%d %s\n", quest->id, quest->category,
           quest->difficulty, quest->reward, progress_bp(quest), quest_status(quest),
           done, total, quest->title);
}

void print_query_list(State *state, const char *mode, const char *category) {
    Quest *items[MAX_QUESTS];
    int count = collect_quests(state, items);
    qsort(items, (size_t)count, sizeof(Quest *), compare_ids);
    int shown = 0;
    for (int i = 0; i < count; i += 1) {
        if (selected(items[i], mode, category)) {
            shown += 1;
        }
    }
    printf("QUESTS %d\n", shown);
    for (int i = 0; i < count; i += 1) {
        if (selected(items[i], mode, category)) {
            print_quest_line(items[i]);
        }
    }
}

int print_detail(State *state, int quest_id) {
    Quest *quest = find_quest(state, quest_id);
    if (quest == NULL) {
        return 0;
    }
    int done = 0;
    int total = 0;
    objective_counts(quest, &done, &total);
    printf("DETAIL %d %s %s %d %d %d %s %d/%d\n", quest->id, quest->title,
           quest->category, quest->difficulty, quest->reward, progress_bp(quest),
           quest_status(quest), done, total);
    for (int i = 0; i < quest->objective_count; i += 1) {
        const Objective *objective = &quest->objectives[i];
        printf("O %d %d %d %s\n", i + 1, objective->weight, objective->done,
               objective->desc);
    }
    return 1;
}
