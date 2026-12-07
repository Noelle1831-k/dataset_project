#include "app.h"

static int floor_mean(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

static int lower_median(const int *points, int count) {
    if (count == 0) {
        return 0;
    }
    int scratch[MAX_EVENTS];
    int index = 0;
    while (index < count) {
        scratch[index] = points[index];
        index += 1;
    }
    index = 1;
    while (index < count) {
        int value = scratch[index];
        int slot = index - 1;
        while (slot >= 0 && scratch[slot] > value) {
            scratch[slot + 1] = scratch[slot];
            slot -= 1;
        }
        scratch[slot + 1] = value;
        index += 1;
    }
    return scratch[(count - 1) / 2];
}

void handle_stats(State *state, const TokenList *args) {
    if (!state->active) {
        printf("ERR STATE\n");
        return;
    }
    if (args->count != 0) {
        printf("ERR STATS_ARGS\n");
        return;
    }
    int points[MAX_EVENTS];
    int count = 0;
    int total = 0;
    int maximum = 0;
    int index = 0;
    while (index < state->event_count && count < MAX_EVENTS) {
        int value = state->events[index].points;
        points[count] = value;
        count += 1;
        total += value;
        if (value > maximum) {
            maximum = value;
        }
        index += 1;
    }
    int home = team_score(state, SIDE_HOME);
    int away = team_score(state, SIDE_AWAY);
    int lead = home - away;
    if (lead < 0) {
        lead = -lead;
    }
    printf("OK STATS events=%d home=%d away=%d lead=%d mean=%d median=%d max=%d\n", count, home, away,
           lead, floor_mean(total, count), lower_median(points, count), maximum);
    int value = 0;
    while (value <= maximum) {
        int hits = 0;
        index = 0;
        while (index < count) {
            if (points[index] == value) {
                hits += 1;
            }
            index += 1;
        }
        if (hits > 0) {
            printf("BUCKET %d %d\n", value, hits);
        }
        value += 1;
    }
}
