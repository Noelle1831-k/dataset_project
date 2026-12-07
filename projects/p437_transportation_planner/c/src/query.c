#include "app.h"

#define EXPANSION_LIMIT 50000

typedef struct Search {
    const AdjTable *table;
    const char *dst;
    long long max_min;
    long long budget;
    int found;
    long long best_cost;
    long long best_dur;
    int best_hops;
    char best_path[MAX_PATH_TEXT];
    int explored;
    char visited[MAX_ROUTES][MAX_CODE_LEN + 1];
    int visited_count;
    char path[MAX_HOPS + 1][MAX_ID_LEN + 1];
} Search;

static int compare_edges(const void *left, const void *right) {
    const Route *a = (const Route *)left;
    const Route *b = (const Route *)right;
    int cmp = strcmp(a->src, b->src);
    if (cmp != 0) {
        return cmp;
    }
    if (a->dur != b->dur) {
        return a->dur < b->dur ? -1 : 1;
    }
    if (a->cost != b->cost) {
        return a->cost < b->cost ? -1 : 1;
    }
    return strcmp(a->rid, b->rid);
}

int collect_routes(const Store *state, const char *mode, Route *out, int cap) {
    int count = 0;
    int index = 0;
    while (index < state->count && count < cap) {
        if (strcmp(mode, "ALL") == 0 || strcmp(state->items[index].mode, mode) == 0) {
            out[count] = state->items[index];
            count += 1;
        }
        index += 1;
    }
    return count;
}

int collect_by_duration(const Store *state, long long max_min, Route *out, int cap) {
    int count = 0;
    int index = 0;
    while (index < state->count && count < cap) {
        if (state->items[index].dur <= max_min) {
            out[count] = state->items[index];
            count += 1;
        }
        index += 1;
    }
    return count;
}

void build_adjacency(const Store *state, AdjTable *table) {
    int index = 0;
    table->count = 0;
    while (index < state->count) {
        table->edges[table->count] = state->items[index];
        table->count += 1;
        index += 1;
    }
    qsort(table->edges, (size_t)table->count, sizeof(Route), compare_edges);
}

static int find_first(const AdjTable *table, const char *src) {
    int low = 0;
    int high = table->count - 1;
    int answer = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        int cmp = strcmp(table->edges[mid].src, src);
        if (cmp < 0) {
            low = mid + 1;
        } else if (cmp > 0) {
            high = mid - 1;
        } else {
            answer = mid;
            high = mid - 1;
        }
    }
    return answer;
}

static int visit_contains(const Search *search, const char *node) {
    int index = 0;
    while (index < search->visited_count) {
        if (strcmp(search->visited[index], node) == 0) {
            return 1;
        }
        index += 1;
    }
    return 0;
}

static void join_path(const Search *search, int hops, char *out, int cap) {
    int used = 0;
    int index = 0;
    out[0] = '\0';
    while (index < hops && used < cap) {
        if (index > 0) {
            used += snprintf(out + used, (size_t)(cap - used), ",");
        }
        if (used >= cap) {
            break;
        }
        used += snprintf(out + used, (size_t)(cap - used), "%s", search->path[index]);
        index += 1;
    }
}

static void search_walk(Search *search, const char *node, int hops,
                        long long cost, long long dur) {
    int first = 0;
    int index = 0;
    if (search->explored >= EXPANSION_LIMIT) {
        return;
    }
    if (strcmp(node, search->dst) == 0 && hops > 0) {
        char joined[MAX_PATH_TEXT];
        join_path(search, hops, joined, MAX_PATH_TEXT);
        int better = 0;
        if (!search->found) {
            better = 1;
        } else if (cost != search->best_cost) {
            better = cost < search->best_cost;
        } else if (dur != search->best_dur) {
            better = dur < search->best_dur;
        } else if (hops != search->best_hops) {
            better = hops < search->best_hops;
        } else {
            better = strcmp(joined, search->best_path) < 0;
        }
        if (better) {
            search->found = 1;
            search->best_cost = cost;
            search->best_dur = dur;
            search->best_hops = hops;
            snprintf(search->best_path, MAX_PATH_TEXT, "%s", joined);
        }
        return;
    }
    if (hops >= MAX_HOPS) {
        return;
    }
    first = find_first(search->table, node);
    if (first < 0) {
        return;
    }
    index = first;
    while (index < search->table->count &&
           strcmp(search->table->edges[index].src, node) == 0) {
        const Route *route = &search->table->edges[index];
        long long next_cost;
        long long next_dur;
        index += 1;
        if (search->explored >= EXPANSION_LIMIT) {
            break;
        }
        search->explored += 1;
        next_cost = cost + route->cost;
        next_dur = dur + route->dur;
        if (next_cost > search->budget || next_dur > search->max_min) {
            continue;
        }
        if (visit_contains(search, route->dst)) {
            continue;
        }
        snprintf(search->visited[search->visited_count], MAX_CODE_LEN + 1, "%s",
                 route->dst);
        search->visited_count += 1;
        snprintf(search->path[hops], MAX_ID_LEN + 1, "%s", route->rid);
        search_walk(search, route->dst, hops + 1, next_cost, next_dur);
        search->visited_count -= 1;
    }
}

void plan_trip(Store *state, const char *src, const char *dst, long long max_min,
               long long budget, char *out, int cap) {
    char left[MAX_CODE_LEN + 1];
    char right[MAX_CODE_LEN + 1];
    AdjTable *table;
    Search *search;
    upper_copy(src, left, MAX_CODE_LEN + 1);
    upper_copy(dst, right, MAX_CODE_LEN + 1);
    if (strcmp(left, right) == 0) {
        snprintf(out, (size_t)cap, "OK PLAN 0 0 0 -");
        return;
    }
    table = (AdjTable *)malloc(sizeof(AdjTable));
    search = (Search *)malloc(sizeof(Search));
    if (table == NULL || search == NULL) {
        free(table);
        free(search);
        snprintf(out, (size_t)cap, "ERR MEM");
        return;
    }
    build_adjacency(state, table);
    memset(search, 0, sizeof(Search));
    search->table = table;
    search->dst = right;
    search->max_min = max_min;
    search->budget = budget;
    snprintf(search->visited[0], MAX_CODE_LEN + 1, "%s", left);
    search->visited_count = 1;
    search_walk(search, left, 0, 0, 0);
    if (!search->found) {
        snprintf(out, (size_t)cap, "ERR NO_ROUTE");
    } else {
        snprintf(out, (size_t)cap, "OK PLAN %d %lld %lld %s", search->best_hops,
                 search->best_cost, search->best_dur, search->best_path);
    }
    free(search);
    free(table);
}
