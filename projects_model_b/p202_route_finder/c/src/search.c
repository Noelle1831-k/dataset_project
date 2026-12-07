#include "common.h"

static int64_t route_weight(const Road *road, const char *mode) {
    if (strcmp(mode, "distance") == 0) {
        return road->distance;
    }
    if (strcmp(mode, "time") == 0) {
        return road->distance * (100 + road->traffic);
    }
    return road->distance * (101 - road->quality);
}

static int node_index(char names[][MAX_NAME_LEN + 1], int count,
                      const char *name) {
    int i;
    for (i = 0; i < count; ++i) {
        if (strcmp(names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

static int collect_nodes(Registry *reg, char names[][MAX_NAME_LEN + 1]) {
    int count = 0;
    int i;
    for (i = 0; i < reg->count && count < MAX_NODES; ++i) {
        const char *ends[2] = {reg->roads[i].src, reg->roads[i].dst};
        int k;
        for (k = 0; k < 2; ++k) {
            if (node_index(names, count, ends[k]) < 0) {
                snprintf(names[count], sizeof(names[count]), "%s", ends[k]);
                ++count;
            }
        }
    }
    return count;
}

static int compare_paths(int a, int b, Registry *reg,
                         int *paths, int *path_len) {
    int common = path_len[a] < path_len[b] ? path_len[a] : path_len[b];
    int i;
    for (i = 0; i < common; ++i) {
        const Road *ea = &reg->roads[paths[a * MAX_ROADS + i]];
        const Road *eb = &reg->roads[paths[b * MAX_ROADS + i]];
        int order = strcmp(ea->id, eb->id);
        if (order != 0) {
            return order;
        }
    }
    return path_len[a] - path_len[b];
}

static int compare_candidate(int from, int edge, int target, Registry *reg,
                             int *paths, int *path_len) {
    int candidate_len = path_len[from] + 1;
    int common = candidate_len < path_len[target] ? candidate_len : path_len[target];
    int i;
    for (i = 0; i < common; ++i) {
        const Road *left;
        const Road *right = &reg->roads[paths[target * MAX_ROADS + i]];
        int order;
        if (i < path_len[from]) {
            left = &reg->roads[paths[from * MAX_ROADS + i]];
        } else {
            left = &reg->roads[edge];
        }
        order = strcmp(left->id, right->id);
        if (order != 0) {
            return order;
        }
    }
    return candidate_len - path_len[target];
}

bool srch_route(Registry *reg, const char *start, const char *goal,
                const char *mode, RouteResult *result) {
    char names[MAX_NODES][MAX_NAME_LEN + 1];
    int64_t dist[MAX_NODES];
    int hops[MAX_NODES];
    int path_len[MAX_NODES];
    bool visited[MAX_NODES];
    int *paths;
    int node_count;
    int start_index;
    int goal_index;
    int iteration;
    int i;
    memset(result, 0, sizeof(*result));
    if (strcmp(start, goal) == 0) {
        result->node_count = 1;
        snprintf(result->nodes[0], sizeof(result->nodes[0]), "%s", start);
        return true;
    }
    node_count = collect_nodes(reg, names);
    start_index = node_index(names, node_count, start);
    goal_index = node_index(names, node_count, goal);
    if (start_index < 0 || goal_index < 0) {
        return false;
    }
    paths = (int *)calloc((size_t)MAX_NODES * MAX_ROADS, sizeof(int));
    if (paths == NULL) {
        return false;
    }
    for (i = 0; i < node_count; ++i) {
        dist[i] = INT64_MAX;
        hops[i] = INT_MAX;
        path_len[i] = 0;
        visited[i] = false;
    }
    dist[start_index] = 0;
    hops[start_index] = 0;
    for (iteration = 0; iteration < node_count; ++iteration) {
        int best = -1;
        int edge;
        for (i = 0; i < node_count; ++i) {
            if (visited[i] || dist[i] == INT64_MAX) {
                continue;
            }
            if (best < 0 || dist[i] < dist[best]
                    || (dist[i] == dist[best] && hops[i] < hops[best])
                    || (dist[i] == dist[best] && hops[i] == hops[best]
                        && compare_paths(i, best, reg, paths, path_len) < 0)) {
                best = i;
            }
        }
        if (best < 0) {
            break;
        }
        visited[best] = true;
        if (best == goal_index) {
            break;
        }
        for (edge = 0; edge < reg->count; ++edge) {
            const Road *road = &reg->roads[edge];
            int target;
            int64_t candidate_cost;
            int candidate_hops;
            bool better;
            if (strcmp(road->src, names[best]) != 0) {
                continue;
            }
            target = node_index(names, node_count, road->dst);
            if (target < 0) {
                continue;
            }
            candidate_cost = dist[best] + route_weight(road, mode);
            candidate_hops = hops[best] + 1;
            better = dist[target] == INT64_MAX;
            if (!better) {
                if (candidate_cost != dist[target]) {
                    better = candidate_cost < dist[target];
                } else if (candidate_hops != hops[target]) {
                    better = candidate_hops < hops[target];
                } else {
                    better = compare_candidate(best, edge, target, reg,
                                               paths, path_len) < 0;
                }
            }
            if (better) {
                dist[target] = candidate_cost;
                hops[target] = candidate_hops;
                if (path_len[best] > 0) {
                    memcpy(paths + target * MAX_ROADS, paths + best * MAX_ROADS,
                           (size_t)path_len[best] * sizeof(int));
                }
                paths[target * MAX_ROADS + path_len[best]] = edge;
                path_len[target] = path_len[best] + 1;
            }
        }
    }
    if (dist[goal_index] == INT64_MAX) {
        free(paths);
        return false;
    }
    result->cost = dist[goal_index];
    result->hops = hops[goal_index];
    result->node_count = 1;
    snprintf(result->nodes[0], sizeof(result->nodes[0]), "%s", start);
    for (i = 0; i < path_len[goal_index] && result->node_count < MAX_ROUTE_NODES; ++i) {
        const Road *road = &reg->roads[paths[goal_index * MAX_ROADS + i]];
        result->distance += road->distance;
        snprintf(result->nodes[result->node_count],
                 sizeof(result->nodes[result->node_count]), "%s", road->dst);
        ++result->node_count;
    }
    free(paths);
    return true;
}

static int compare_filter(const void *left, const void *right) {
    const Road *a = (const Road *)left;
    const Road *b = (const Road *)right;
    if (a->quality != b->quality) {
        return a->quality > b->quality ? -1 : 1;
    }
    if (a->traffic != b->traffic) {
        return a->traffic < b->traffic ? -1 : 1;
    }
    if (a->distance != b->distance) {
        return a->distance < b->distance ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int srch_filter(Registry *reg, const FilterCriteria *criteria,
                Road *out, int max) {
    int total = reg_all(reg, out, max);
    int kept = 0;
    int i;
    int limit;
    for (i = 0; i < total; ++i) {
        if (criteria->has_from && strcmp(out[i].src, criteria->from_node) != 0) {
            continue;
        }
        if (criteria->has_to && strcmp(out[i].dst, criteria->to_node) != 0) {
            continue;
        }
        if (out[i].quality < criteria->min_quality) {
            continue;
        }
        if (out[i].traffic > criteria->max_traffic) {
            continue;
        }
        out[kept++] = out[i];
    }
    qsort(out, (size_t)kept, sizeof(Road), compare_filter);
    limit = (int)criteria->limit;
    return kept < limit ? kept : limit;
}

static int compare_rank(const void *left, const void *right) {
    const RankItem *a = (const RankItem *)left;
    const RankItem *b = (const RankItem *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->road.quality != b->road.quality) {
        return a->road.quality > b->road.quality ? -1 : 1;
    }
    if (a->road.traffic != b->road.traffic) {
        return a->road.traffic < b->road.traffic ? -1 : 1;
    }
    if (a->road.distance != b->road.distance) {
        return a->road.distance < b->road.distance ? -1 : 1;
    }
    return strcmp(a->road.id, b->road.id);
}

int srch_leaderboard(Registry *reg, const char *mode, int64_t limit,
                     RankItem *out, int max) {
    int count = reg_size(reg);
    int i;
    int take;
    if (count > max) {
        count = max;
    }
    for (i = 0; i < count; ++i) {
        out[i].road = reg->roads[i];
        out[i].score = met_score(&out[i].road, mode);
    }
    qsort(out, (size_t)count, sizeof(RankItem), compare_rank);
    take = (int)limit;
    return count < take ? count : take;
}
