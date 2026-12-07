#include "app.h"

static int rank_code = 0;

static int metric_of(const Body *body, int code) {
    if (code == 0) {
        return body_score(body);
    }
    if (code == 1) {
        return body->dist;
    }
    if (code == 2) {
        return body->radius;
    }
    return body->moons;
}

static int code_for(const char *field) {
    if (strcmp(field, "score") == 0) {
        return 0;
    }
    if (strcmp(field, "dist") == 0) {
        return 1;
    }
    if (strcmp(field, "radius") == 0) {
        return 2;
    }
    return 3;
}

int rank_field(const char *field) {
    return strcmp(field, "score") == 0 || strcmp(field, "dist") == 0 ||
           strcmp(field, "radius") == 0 || strcmp(field, "moons") == 0;
}

static int compare_rank(const void *left, const void *right) {
    const Body *first = *(const Body *const *)left;
    const Body *second = *(const Body *const *)right;
    int first_value = metric_of(first, rank_code);
    int second_value = metric_of(second, rank_code);
    if (first_value != second_value) {
        return first_value > second_value ? -1 : 1;
    }
    return strcmp(first->id, second->id);
}

void print_top(Store *state, const char *field, int limit) {
    const Body *ordered[MAX_BODIES];
    for (int index = 0; index < state->count; index += 1) {
        ordered[index] = &state->items[index];
    }
    rank_code = code_for(field);
    qsort(ordered, (size_t)state->count, sizeof(const Body *), compare_rank);
    int shown = limit;
    if (shown > state->count) {
        shown = state->count;
    }
    for (int index = 0; index < shown; index += 1) {
        printf("%d %s %d\n", index + 1, ordered[index]->id,
               metric_of(ordered[index], rank_code));
    }
    printf("END %d\n", shown);
}

void print_route(Store *state, const char *start, int budget) {
    int current = find_body(state, start);
    int visited[MAX_BODIES];
    int path[MAX_BODIES];
    memset(visited, 0, sizeof(visited));
    int path_len = 1;
    path[0] = current;
    visited[current] = 1;
    int total = 0;
    while (true) {
        int best = -1;
        int best_hop = 0;
        for (int index = 0; index < state->count; index += 1) {
            if (visited[index]) {
                continue;
            }
            int hop = state->items[index].dist - state->items[current].dist;
            if (hop < 0) {
                hop = -hop;
            }
            if (best < 0 || hop < best_hop ||
                (hop == best_hop && strcmp(state->items[index].id, state->items[best].id) < 0)) {
                best = index;
                best_hop = hop;
            }
        }
        if (best < 0) {
            break;
        }
        if (total + best_hop > budget) {
            break;
        }
        total += best_hop;
        visited[best] = 1;
        path[path_len] = best;
        path_len += 1;
        current = best;
    }
    printf("ROUTE");
    for (int index = 0; index < path_len; index += 1) {
        printf(" %s", state->items[path[index]].id);
    }
    printf("\nCOST %d\nEND %d\n", total, path_len);
}
