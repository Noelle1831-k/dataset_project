#include "common.h"

typedef enum {
    SORT_ID = 0,
    SORT_MINUTES,
    SORT_KM,
    SORT_COST,
    SORT_SAFETY,
    SORT_MODE,
} SortKind;

typedef struct {
    char name[MAX_NAME + 1];
} Node;

typedef struct {
    Node *items;
    size_t len;
    size_t cap;
} NodeVec;

typedef struct {
    int src_index;
    int dst_index;
    int route_index;
} EdgeRef;

typedef struct {
    bool reachable;
    int64_t minutes;
    int64_t hops;
    int path[MAX_PATH];
    int path_len;
} PathLabel;

static SortKind sort_kind;

static int compare_text(const char *left, const char *right) {
    int order = strcmp(left, right);
    if (order < 0) {
        return -1;
    }
    return order > 0 ? 1 : 0;
}

static int compare_routes(const void *left_ptr, const void *right_ptr) {
    const Route *left = left_ptr;
    const Route *right = right_ptr;
    int order = 0;
    if (sort_kind == SORT_MINUTES && left->minutes != right->minutes) {
        order = left->minutes < right->minutes ? -1 : 1;
    } else if (sort_kind == SORT_KM && left->km != right->km) {
        order = left->km < right->km ? -1 : 1;
    } else if (sort_kind == SORT_COST && left->cost != right->cost) {
        order = left->cost < right->cost ? -1 : 1;
    } else if (sort_kind == SORT_SAFETY && left->safety != right->safety) {
        order = left->safety < right->safety ? -1 : 1;
    } else if (sort_kind == SORT_MODE) {
        order = compare_text(left->mode, right->mode);
    }
    if (order == 0) {
        order = compare_text(left->id, right->id);
    }
    return order;
}

void srch_free_filter(FilterResult *result) {
    rv_free(&result->shown);
}

void srch_filter(const Registry *registry, const PairMap *query,
                 FilterResult *result) {
    result->status = ST_OK;
    result->matched = 0;
    rv_init(&result->shown);
    char mode[MAX_TOKEN];
    bool use_mode = false;
    const char *raw_mode = pair_get(query, "mode");
    if (raw_mode != NULL) {
        use_mode = true;
        strcpy(mode, raw_mode);
        lex_upper(mode);
        if (!dom_valid_mode(mode)) {
            result->status = ST_BAD_MODE;
            return;
        }
    }
    bool use_max = false;
    int64_t max_minutes = 0;
    const char *raw_max = pair_get(query, "max_minutes");
    if (raw_max != NULL) {
        use_max = true;
        if (!lex_parse_uint(raw_max, 0, 1440, &max_minutes)) {
            result->status = ST_BOUNDS;
            return;
        }
    }
    bool use_safety = false;
    int64_t min_safety = 0;
    const char *raw_safety = pair_get(query, "min_safety");
    if (raw_safety != NULL) {
        use_safety = true;
        if (!lex_parse_uint(raw_safety, 0, 100, &min_safety)) {
            result->status = ST_BOUNDS;
            return;
        }
    }
    char field[MAX_TOKEN] = "id";
    const char *raw_sort = pair_get(query, "sort");
    if (raw_sort != NULL) {
        strcpy(field, raw_sort);
        lex_lower(field);
    }
    if (strcmp(field, "id") == 0) {
        sort_kind = SORT_ID;
    } else if (strcmp(field, "minutes") == 0) {
        sort_kind = SORT_MINUTES;
    } else if (strcmp(field, "km") == 0) {
        sort_kind = SORT_KM;
    } else if (strcmp(field, "cost") == 0) {
        sort_kind = SORT_COST;
    } else if (strcmp(field, "safety") == 0) {
        sort_kind = SORT_SAFETY;
    } else if (strcmp(field, "mode") == 0) {
        sort_kind = SORT_MODE;
    } else {
        result->status = ST_FIELD;
        return;
    }
    bool use_limit = false;
    int64_t limit = 0;
    const char *raw_limit = pair_get(query, "limit");
    if (raw_limit != NULL) {
        use_limit = true;
        if (!lex_parse_uint(raw_limit, 1, 100, &limit)) {
            result->status = ST_BOUNDS;
            return;
        }
    }
    for (size_t index = 0; index < registry->len; ++index) {
        const Route *route = &registry->items[index];
        if (use_mode && strcmp(route->mode, mode) != 0) {
            continue;
        }
        if (use_max && route->minutes > max_minutes) {
            continue;
        }
        if (use_safety && route->safety < min_safety) {
            continue;
        }
        if (!rv_push(&result->shown, route)) {
            result->status = ST_EMPTY;
            return;
        }
    }
    result->matched = result->shown.len;
    qsort(result->shown.items, result->shown.len, sizeof(Route),
          compare_routes);
    if (use_limit && result->shown.len > (size_t)limit) {
        result->shown.len = (size_t)limit;
    }
}

static bool node_add(NodeVec *nodes, const char *name) {
    for (size_t index = 0; index < nodes->len; ++index) {
        if (strcmp(nodes->items[index].name, name) == 0) {
            return true;
        }
    }
    if (nodes->len == nodes->cap) {
        size_t next_cap = nodes->cap == 0 ? 8 : nodes->cap * 2;
        Node *grown = realloc(nodes->items, next_cap * sizeof(Node));
        if (grown == NULL) {
            return false;
        }
        nodes->items = grown;
        nodes->cap = next_cap;
    }
    strcpy(nodes->items[nodes->len].name, name);
    nodes->len += 1;
    return true;
}

static int node_find(const NodeVec *nodes, const char *name) {
    for (size_t index = 0; index < nodes->len; ++index) {
        if (strcmp(nodes->items[index].name, name) == 0) {
            return (int)index;
        }
    }
    return -1;
}

static bool candidate_better(const Registry *registry, int64_t minutes,
                             int64_t hops, const int *path, int path_len,
                             const PathLabel *current) {
    if (!current->reachable || minutes < current->minutes) {
        return true;
    }
    if (minutes > current->minutes) {
        return false;
    }
    if (hops != current->hops) {
        return hops < current->hops;
    }
    int shared = path_len < current->path_len ? path_len : current->path_len;
    for (int index = 0; index < shared; ++index) {
        int order = compare_text(registry->items[path[index]].id,
                                 registry->items[current->path[index]].id);
        if (order != 0) {
            return order < 0;
        }
    }
    return path_len < current->path_len;
}

void srch_free_plan(PlanResult *result) {
    rv_free(&result->legs);
}

void srch_plan(const Registry *registry, const char *src, const char *dst,
               const char *mode, bool use_mode, PlanResult *result) {
    result->status = ST_OK;
    rv_init(&result->legs);
    NodeVec nodes;
    nodes.items = NULL;
    nodes.len = 0;
    nodes.cap = 0;
    for (size_t index = 0; index < registry->len; ++index) {
        node_add(&nodes, registry->items[index].src);
        node_add(&nodes, registry->items[index].dst);
    }
    int src_index = node_find(&nodes, src);
    int dst_index = node_find(&nodes, dst);
    if (src_index < 0 || dst_index < 0) {
        result->status = ST_NO_ROUTE;
        free(nodes.items);
        return;
    }
    EdgeRef *edges = malloc(registry->len * sizeof(EdgeRef));
    if (edges == NULL) {
        result->status = ST_EMPTY;
        free(nodes.items);
        return;
    }
    size_t edge_count = 0;
    for (size_t index = 0; index < registry->len; ++index) {
        const Route *route = &registry->items[index];
        if (use_mode && strcmp(route->mode, mode) != 0) {
            continue;
        }
        int from = node_find(&nodes, route->src);
        int to = node_find(&nodes, route->dst);
        if (from >= 0 && to >= 0) {
            edges[edge_count].src_index = from;
            edges[edge_count].dst_index = to;
            edges[edge_count].route_index = (int)index;
            edge_count += 1;
        }
    }
    PathLabel *best = calloc(nodes.len, sizeof(PathLabel));
    if (best == NULL) {
        free(edges);
        free(nodes.items);
        result->status = ST_EMPTY;
        return;
    }
    best[src_index].reachable = true;
    best[src_index].minutes = 0;
    best[src_index].hops = 0;
    best[src_index].path_len = 0;
    size_t passes = nodes.len > 0 ? nodes.len - 1 : 0;
    for (size_t pass = 0; pass < passes; ++pass) {
        bool changed = false;
        for (size_t edge_index = 0; edge_index < edge_count; ++edge_index) {
            const EdgeRef *edge = &edges[edge_index];
            const PathLabel *base = &best[edge->src_index];
            if (!base->reachable) {
                continue;
            }
            PathLabel *current = &best[edge->dst_index];
            int64_t minutes = base->minutes +
                              registry->items[edge->route_index].minutes;
            int candidate_path[MAX_PATH];
            if (base->path_len >= MAX_PATH) {
                continue;
            }
            memcpy(candidate_path, base->path,
                   (size_t)base->path_len * sizeof(int));
            candidate_path[base->path_len] = edge->route_index;
            if (candidate_better(registry, minutes, base->hops + 1,
                                 candidate_path, base->path_len + 1,
                                 current)) {
                current->reachable = true;
                current->minutes = minutes;
                current->hops = base->hops + 1;
                memcpy(current->path, candidate_path,
                       (size_t)(base->path_len + 1) * sizeof(int));
                current->path_len = base->path_len + 1;
                changed = true;
            }
        }
        if (!changed) {
            break;
        }
    }
    PathLabel *label = &best[dst_index];
    if (!label->reachable || label->minutes <= 0) {
        result->status = ST_NO_ROUTE;
    } else {
        for (int index = 0; index < label->path_len; ++index) {
            rv_push(&result->legs, &registry->items[label->path[index]]);
        }
    }
    free(best);
    free(edges);
    free(nodes.items);
}
