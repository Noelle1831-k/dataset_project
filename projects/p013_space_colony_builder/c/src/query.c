#include "app.h"

int ordered_ids(const State *state, int *ids) {
    int count = 0;
    int index = 0;
    int position = 0;
    for (index = 0; index < state->structure_count; index += 1) {
        int value = state->structures[index].id;
        position = count;
        while (position > 0 && ids[position - 1] > value) {
            ids[position] = ids[position - 1];
            position -= 1;
        }
        ids[position] = value;
        count += 1;
    }
    return count;
}

int list_type_ids(const State *state, int type_id, int *ids) {
    int ordered[MAX_STRUCTURES];
    int total = ordered_ids(state, ordered);
    int count = 0;
    int index = 0;
    for (index = 0; index < total; index += 1) {
        Structure *item = find_structure((State *)state, ordered[index]);
        if (item != NULL && item->type == type_id) {
            ids[count] = item->id;
            count += 1;
        }
    }
    return count;
}

Structure *lookup_structure(State *state, int structure_id) {
    return find_structure(state, structure_id);
}

void format_structure(const Structure *item, char *out, size_t capacity) {
    snprintf(out, capacity, "S id=%d type=%s level=%d score=%d",
             item->id, type_name(item->type), item->level,
             structure_score(item));
}

void format_rank(const Structure *item, int rank, char *out, size_t capacity) {
    snprintf(out, capacity, "R rank=%d id=%d type=%s level=%d score=%d",
             rank, item->id, type_name(item->type), item->level,
             structure_score(item));
}

void format_state_line(const State *state, char *out, size_t capacity) {
    snprintf(out, capacity,
             "STATE planet=%s tick=%d pop=%d cap=%d metal=%d energy=%d "
             "food=%d science=%d alerts=%d",
             state->planet, state->tick, state->pop, total_capacity(state),
             state->metal, state->energy, state->food, state->science,
             state->alerts);
}

void format_stats_line(const State *state, char *out, size_t capacity) {
    Stats summary = compute_stats(state);
    snprintf(out, capacity,
             "STATS structures=%d levels=%d cap=%d mean=%d median=%d "
             "top=%s score=%d alerts=%d",
             summary.count, summary.levels, summary.capacity, summary.mean,
             summary.median, summary.dominant, summary.score, state->alerts);
}
