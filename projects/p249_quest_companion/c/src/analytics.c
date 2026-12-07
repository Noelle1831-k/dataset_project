#include "app.h"

static int count_categories(State *state) {
    const char *names[MAX_QUESTS];
    int count = 0;
    for (int i = 0; i < state->quest_count; i += 1) {
        int found = 0;
        for (int j = 0; j < count; j += 1) {
            if (strcmp(names[j], state->quests[i].category) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            names[count] = state->quests[i].category;
            count += 1;
        }
    }
    return count;
}

void print_stats(State *state) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    long long progress_sum = 0;
    for (int i = 0; i < state->quest_count; i += 1) {
        Quest *quest = &state->quests[i];
        stats.quests += 1;
        if (strcmp(quest_status(quest), "DONE") == 0) {
            stats.done += 1;
        } else {
            stats.open += 1;
        }
        int done = 0;
        int total = 0;
        objective_counts(quest, &done, &total);
        stats.objectives += total;
        stats.done_objectives += done;
        stats.reward_total += quest->reward;
        progress_sum += progress_bp(quest);
    }
    if (stats.quests > 0) {
        stats.progress_average = (int)(progress_sum / stats.quests);
    }
    stats.categories = count_categories(state);
    printf("STATS quests=%d open=%d done=%d objs=%d done_objs=%d reward_total=%d progress_avg=%d categories=%d\n",
           stats.quests, stats.open, stats.done, stats.objectives,
           stats.done_objectives, stats.reward_total, stats.progress_average,
           stats.categories);
}
