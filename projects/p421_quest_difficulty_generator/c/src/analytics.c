#include "app.h"

static int compare_score(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return a - b;
}

static int median_of(int *scores, int count) {
    int middle = count / 2;
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return scores[middle];
    }
    return (scores[middle - 1] + scores[middle]) / 2;
}

void stats_report(Store *store, Out *out) {
    int scores[MAX_QUESTS];
    int count = store->count;
    int total = 0;
    int easy = 0;
    int normal = 0;
    int hard = 0;
    int epic = 0;
    int i = 0;
    while (i < count) {
        scores[i] = quest_score(&store->quests[i]);
        total += scores[i];
        i += 1;
    }
    qsort(scores, (size_t)count, sizeof(int), compare_score);
    int average = count > 0 ? total / count : 0;
    int median = median_of(scores, count);
    int minimum = count > 0 ? scores[0] : 0;
    int maximum = count > 0 ? scores[count - 1] : 0;
    i = 0;
    while (i < count) {
        const char *grade = grade_for(quest_score(&store->quests[i]));
        if (strcmp(grade, "Easy") == 0) {
            easy += 1;
        } else if (strcmp(grade, "Normal") == 0) {
            normal += 1;
        } else if (strcmp(grade, "Hard") == 0) {
            hard += 1;
        } else {
            epic += 1;
        }
        i += 1;
    }
    out_append(out,
               "OK STATS count=%d total=%d avg=%d median=%d min=%d max=%d "
               "easy=%d normal=%d hard=%d epic=%d",
               count, total, average, median, minimum, maximum, easy, normal,
               hard, epic);
}
