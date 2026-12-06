#include "app.h"

static int score_total(const Event *event) {
    return event->home_score + event->away_score;
}

static int comes_after(const Store *state, int left, int right) {
    const Event *first = &state->events[left];
    const Event *second = &state->events[right];
    if (first->date != second->date) {
        return first->date > second->date;
    }
    return first->id > second->id;
}

void rank_indices(const Store *state, int *indices, int count) {
    for (int position = 1; position < count; position++) {
        int current = indices[position];
        int scan = position - 1;
        while (scan >= 0 && comes_after(state, indices[scan], current)) {
            indices[scan + 1] = indices[scan];
            scan--;
        }
        indices[scan + 1] = current;
    }
}

int rank_top_played(const Store *state) {
    int best_id = 0;
    int best_score = -1;
    for (int index = 0; index < state->event_count; index++) {
        const Event *event = &state->events[index];
        if (!event->played) {
            continue;
        }
        int total = score_total(event);
        if (total > best_score) {
            best_score = total;
            best_id = event->id;
        } else if (total == best_score && (best_id == 0 || event->id < best_id)) {
            best_id = event->id;
        }
    }
    return best_id;
}
