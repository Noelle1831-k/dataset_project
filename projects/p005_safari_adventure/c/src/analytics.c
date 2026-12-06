#include "app.h"

static int compare_score(const void *left, const void *right) {
    const int *a = (const int *)left;
    const int *b = (const int *)right;
    return *a - *b;
}

int median_value(int *scores, int count) {
    if (count == 0) {
        return 0;
    }
    qsort(scores, (size_t)count, sizeof(int), compare_score);
    int middle = count / 2;
    if (count % 2 == 1) {
        return scores[middle];
    }
    return (scores[middle - 1] + scores[middle]) / 2;
}

static int habitat_count(const Engine *engine, const char *name) {
    int total = 0;
    for (int index = 0; index < engine->animal_count; index += 1) {
        if (strcmp(engine->animals[index].habitat, name) == 0) {
            total += 1;
        }
    }
    return total;
}

const char *common_habitat(const Engine *engine) {
    if (engine->animal_count == 0) {
        return "none";
    }
    const char *names[3] = {"delta", "highland", "savanna"};
    const char *winner = "none";
    int best = -1;
    for (int index = 0; index < 3; index += 1) {
        int value = habitat_count(engine, names[index]);
        if (value > best) {
            best = value;
            winner = names[index];
        }
    }
    return winner;
}

void cmd_stats(const Engine *engine) {
    int count = engine->animal_count;
    int score = total_score(engine);
    int scores[MAX_ANIMALS];
    int rare = 0;
    for (int index = 0; index < count; index += 1) {
        scores[index] = engine->animals[index].score;
        if (engine->animals[index].rarity >= 4) {
            rare += 1;
        }
    }
    int mean = count > 0 ? score / count : 0;
    int median = median_value(scores, count);
    int top = best_score(engine);
    int tracked = tracked_count(engine);
    printf("STATS animals=%d tracked=%d untracked=%d total_score=%d mean=%d median=%d top=%d rare=%d common=%s\n",
        count, tracked, count - tracked, score, mean, median, top, rare, common_habitat(engine));
}
