#include "app.h"

typedef struct {
    int distance;
    char id[MAX_ID + 1];
    char kind;
    int hp;
} NearHit;

static int compare_ids(const void *left, const void *right) {
    const Entity *a = (const Entity *)left;
    const Entity *b = (const Entity *)right;
    return strcmp(a->id, b->id);
}

static int compare_hits(const void *left, const void *right) {
    const NearHit *a = (const NearHit *)left;
    const NearHit *b = (const NearHit *)right;
    if (a->distance != b->distance) {
        return a->distance < b->distance ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void query_state(const GameState *state) {
    analytics_print_state(state);
}

void query_list(const GameState *state) {
    Entity copy[MAX_ENTITIES];
    int count = state->entity_count;
    memcpy(copy, state->entities, (size_t)count * sizeof(Entity));
    qsort(copy, (size_t)count, sizeof(Entity), compare_ids);
    printf("LIST %d\n", count);
    int index = 0;
    while (index < count) {
        int dx = copy[index].x - state->ship.x;
        int dy = copy[index].y - state->ship.y;
        if (dx < 0) {
            dx = -dx;
        }
        if (dy < 0) {
            dy = -dy;
        }
        int dist = dx > dy ? dx : dy;
        printf("ENTITY %s %c x=%d y=%d hp=%d maxhp=%d threat=%d dist=%d\n",
               copy[index].id, copy[index].kind, copy[index].x, copy[index].y,
               copy[index].hp, copy[index].max_hp, copy[index].threat, dist);
        index += 1;
    }
}

void query_rank(const GameState *state) {
    Entity selected[5];
    int count = 0;
    ranking_top_enemies(state, selected, &count, 5);
    printf("RANK %d\n", count);
    int index = 0;
    while (index < count) {
        int dist = ranking_chebyshev(selected[index].x, selected[index].y,
                                     state->ship.x, state->ship.y);
        printf("R %d %s threat=%d hp=%d dist=%d\n", index + 1, selected[index].id,
               selected[index].threat, selected[index].hp, dist);
        index += 1;
    }
}

void query_near(const GameState *state, int x_value, int y_value, int radius) {
    NearHit hits[MAX_ENTITIES];
    int count = 0;
    int index = 0;
    while (index < state->entity_count) {
        const Entity *entity = &state->entities[index];
        int distance = ranking_chebyshev(entity->x, entity->y, x_value, y_value);
        if (distance <= radius) {
            hits[count].distance = distance;
            strcpy(hits[count].id, entity->id);
            hits[count].kind = entity->kind;
            hits[count].hp = entity->hp;
            count += 1;
        }
        index += 1;
    }
    qsort(hits, (size_t)count, sizeof(NearHit), compare_hits);
    printf("NEAR %d\n", count);
    index = 0;
    while (index < count) {
        printf("N %s %c dist=%d hp=%d\n", hits[index].id, hits[index].kind,
               hits[index].distance, hits[index].hp);
        index += 1;
    }
}

void query_stats(const GameState *state) {
    analytics_print_stats(state);
}
