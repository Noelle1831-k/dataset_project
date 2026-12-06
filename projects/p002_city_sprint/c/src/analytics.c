#include "app.h"

int analytics_average(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

void analytics_print_stats(const RaceState *state) {
    int count = state->racer_count;
    int total = 0;
    for (int index = 0; index < count; index += 1) {
        total += state->racers[index].progress;
    }
    int average = analytics_average(total, count);
    int finished = ranking_finished_count(state);
    int best = ranking_best_progress(state);
    int leader = ranking_leader_id(state);
    printf("STATS racers=%d total=%d avg=%d finished=%d leader=", count, total, average, finished);
    if (leader < 0) {
        printf("-");
    } else {
        printf("%d", leader);
    }
    printf(" best=%d\n", best);
}
