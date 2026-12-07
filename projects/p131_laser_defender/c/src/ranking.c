#include "app.h"

static int compare_threat(const void *left, const void *right) {
    const Entity *a = (const Entity *)left;
    const Entity *b = (const Entity *)right;
    if (a->threat != b->threat) {
        return a->threat > b->threat ? -1 : 1;
    }
    if (a->hp != b->hp) {
        return a->hp > b->hp ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int compare_ints(const void *left, const void *right) {
    const int *a = (const int *)left;
    const int *b = (const int *)right;
    if (*a < *b) {
        return -1;
    }
    if (*a > *b) {
        return 1;
    }
    return 0;
}

int ranking_chebyshev(int x1, int y1, int x2, int y2) {
    int dx = x1 - x2;
    int dy = y1 - y2;
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    return dx > dy ? dx : dy;
}

void ranking_top_enemies(const GameState *state, Entity *selected, int *count, int limit) {
    Entity candidates[MAX_ENTITIES];
    int total = 0;
    int index = 0;
    while (index < state->entity_count) {
        const Entity *entity = &state->entities[index];
        if (entity->kind == 'E') {
            candidates[total] = *entity;
            total += 1;
        }
        index += 1;
    }
    qsort(candidates, (size_t)total, sizeof(Entity), compare_threat);
    int keep = total < limit ? total : limit;
    int position = 0;
    while (position < keep) {
        selected[position] = candidates[position];
        position += 1;
    }
    *count = keep;
}

int ranking_nearest_enemy(const GameState *state) {
    int best = 999;
    int found = 0;
    int index = 0;
    while (index < state->entity_count) {
        const Entity *entity = &state->entities[index];
        if (entity->kind != 'E') {
            index += 1;
            continue;
        }
        int distance = ranking_chebyshev(entity->x, entity->y,
                                         state->ship.x, state->ship.y);
        if (!found || distance < best) {
            best = distance;
            found = 1;
        }
        index += 1;
    }
    return best;
}

ThreatSummary ranking_threat_summary(const GameState *state) {
    ThreatSummary summary;
    memset(&summary, 0, sizeof(ThreatSummary));
    int threats[MAX_ENTITIES];
    int count = 0;
    int index = 0;
    while (index < state->entity_count) {
        const Entity *entity = &state->entities[index];
        if (entity->kind == 'E') {
            threats[count] = entity->threat;
            count += 1;
        }
        index += 1;
    }
    if (count == 0) {
        return summary;
    }
    qsort(threats, (size_t)count, sizeof(int), compare_ints);
    int position = 0;
    while (position < count) {
        summary.total += threats[position];
        position += 1;
    }
    summary.average = summary.total / count;
    if (count % 2 == 1) {
        summary.median = threats[count / 2];
    } else {
        summary.median = (threats[count / 2 - 1] + threats[count / 2]) / 2;
    }
    position = 0;
    while (position < count) {
        if (threats[position] > summary.average) {
            summary.high += 1;
        }
        position += 1;
    }
    summary.maximum = threats[count - 1];
    return summary;
}
