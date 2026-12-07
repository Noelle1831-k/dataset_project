#include "common.h"

static int compare_route_segment(const void *left, const void *right)
{
    const Segment *a = (const Segment *)left;
    const Segment *b = (const Segment *)right;
    int order = strcmp(a->origin, b->origin);
    if (order != 0) {
        return order;
    }
    order = strcmp(a->dest, b->dest);
    if (order != 0) {
        return order;
    }
    return strcmp(a->sid, b->sid);
}

static int compare_segment_id(const void *left, const void *right)
{
    const Segment *a = (const Segment *)left;
    const Segment *b = (const Segment *)right;
    return strcmp(a->sid, b->sid);
}

static int compare_segment_volume(const void *left, const void *right)
{
    const Segment *a = (const Segment *)left;
    const Segment *b = (const Segment *)right;
    if (a->volume_vph != b->volume_vph) {
        return a->volume_vph > b->volume_vph ? -1 : 1;
    }
    return strcmp(a->sid, b->sid);
}

static int compare_segment_delay(const void *left, const void *right)
{
    const Segment *a = (const Segment *)left;
    const Segment *b = (const Segment *)right;
    const int64_t delay_a = dom_delay_sec(a, 1);
    const int64_t delay_b = dom_delay_sec(b, 1);
    if (delay_a != delay_b) {
        return delay_a > delay_b ? -1 : 1;
    }
    return strcmp(a->sid, b->sid);
}

static int compare_segment_congestion(const void *left, const void *right)
{
    const Segment *a = (const Segment *)left;
    const Segment *b = (const Segment *)right;
    const int64_t score_a = dom_congestion_bps(a, 1);
    const int64_t score_b = dom_congestion_bps(b, 1);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    return strcmp(a->sid, b->sid);
}

static int add_node(char nodes[MAX_NODES][MAX_ID_LEN + 1], int *count, const char *name)
{
    int i;
    for (i = 0; i < *count; ++i) {
        if (strcmp(nodes[i], name) == 0) {
            return i;
        }
    }
    if (*count >= MAX_NODES) {
        return -1;
    }
    snprintf(nodes[*count], MAX_ID_LEN + 1, "%s", name);
    *count += 1;
    return *count - 1;
}

static int find_node(const char nodes[MAX_NODES][MAX_ID_LEN + 1], int count,
                     const char *name)
{
    int i;
    for (i = 0; i < count; ++i) {
        if (strcmp(nodes[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

StatusCode srch_forecast(const Registry *registry, const Pairs *pairs, Response *response)
{
    static const char *const allowed[] = {"id", "horizon"};
    StatusCode status;
    char sid[MAX_ID_LEN + 1];
    int64_t horizon;
    int64_t volume;
    int64_t score;
    int64_t delay;
    int64_t pressure;
    Segment *segment;
    char line[MAX_LINE];
    response->count = 0;
    status = lex_reject_extra(pairs, allowed, 2);
    if (status != ST_OK) {
        return status;
    }
    status = lex_id(pairs, "id", true, "", sid);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(pairs, "horizon", 1, 24, false, 1, &horizon);
    if (status != ST_OK) {
        return status;
    }
    status = reg_get(registry, sid, &segment);
    if (status != ST_OK) {
        return status;
    }
    volume = dom_demand_volume(segment, horizon);
    score = dom_congestion_bps(segment, horizon);
    delay = dom_delay_sec(segment, horizon);
    pressure = (volume * 10000) / segment->capacity_vph;
    if (pressure > 10000) {
        pressure = 10000;
    }
    snprintf(line, sizeof(line),
             "PREDICT id=%s horizon=%" PRId64 " volume=%" PRId64
             " base_sec=%" PRId64 " pressure_bps=%" PRId64
             " congestion_bps=%" PRId64 " delay_sec=%" PRId64 " level=%s",
             segment->sid, horizon, volume, dom_base_time_sec(segment),
             pressure, score, delay, dom_level_name(score));
    resp_add(response, line);
    return ST_OK;
}

StatusCode srch_route(const Registry *registry, const Pairs *pairs, Response *response)
{
    static const char *const allowed[] = {"from", "to", "horizon"};
    static char nodes[MAX_NODES][MAX_ID_LEN + 1];
    StatusCode status;
    char origin[MAX_ID_LEN + 1];
    char dest[MAX_ID_LEN + 1];
    char pathbuf[MAX_LINE];
    int64_t horizon;
    int64_t distances[MAX_NODES];
    int64_t hops[MAX_NODES];
    int previous_node[MAX_NODES];
    int previous_edge[MAX_NODES];
    bool visited[MAX_NODES];
    int path[MAX_SEGMENTS];
    Segment ordered[MAX_SEGMENTS];
    int ordered_count;
    int node_count = 0;
    int origin_index;
    int dest_index;
    int path_count = 0;
    int cursor;
    int i;
    bool has_edge = false;
    int64_t distance = 0;
    size_t used = 0;
    char line[MAX_LINE];
    response->count = 0;
    status = lex_reject_extra(pairs, allowed, 3);
    if (status != ST_OK) {
        return status;
    }
    status = lex_id(pairs, "from", true, "", origin);
    if (status != ST_OK) {
        return status;
    }
    status = lex_id(pairs, "to", true, "", dest);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(pairs, "horizon", 1, 24, false, 1, &horizon);
    if (status != ST_OK) {
        return status;
    }
    if (strcmp(origin, dest) == 0) {
        snprintf(line, sizeof(line),
                 "ROUTE from=%s to=%s segments=0 time_sec=0 distance_m=0 path=-",
                 origin, dest);
        resp_add(response, line);
        return ST_OK;
    }
    ordered_count = reg_values(registry, ordered, MAX_SEGMENTS);
    qsort(ordered, (size_t)ordered_count, sizeof(Segment), compare_route_segment);
    for (i = 0; i < ordered_count; ++i) {
        if (ordered[i].status == 0) {
            if (add_node(nodes, &node_count, ordered[i].origin) < 0 ||
                add_node(nodes, &node_count, ordered[i].dest) < 0) {
                return ST_STATE;
            }
        }
    }
    origin_index = find_node(nodes, node_count, origin);
    dest_index = find_node(nodes, node_count, dest);
    for (i = 0; i < ordered_count; ++i) {
        if (ordered[i].status == 0 && strcmp(ordered[i].origin, origin) == 0) {
            has_edge = true;
        }
    }
    if (origin_index < 0 || !has_edge) {
        return ST_NOT_FOUND;
    }
    if (dest_index < 0) {
        return ST_NOT_FOUND;
    }
    for (i = 0; i < node_count; ++i) {
        distances[i] = -1;
        hops[i] = -1;
        previous_node[i] = -1;
        previous_edge[i] = -1;
        visited[i] = false;
    }
    distances[origin_index] = 0;
    hops[origin_index] = 0;
    while (true) {
        int best = -1;
        for (i = 0; i < node_count; ++i) {
            if (visited[i] || distances[i] < 0) {
                continue;
            }
            if (best < 0 || distances[i] < distances[best] ||
                (distances[i] == distances[best] && hops[i] < hops[best]) ||
                (distances[i] == distances[best] && hops[i] == hops[best] &&
                 strcmp(nodes[i], nodes[best]) < 0)) {
                best = i;
            }
        }
        if (best < 0 || best == dest_index) {
            break;
        }
        visited[best] = true;
        for (i = 0; i < ordered_count; ++i) {
            const Segment *edge = &ordered[i];
            int target;
            int64_t candidate;
            int64_t candidate_hops;
            if (edge->status != 0 || strcmp(edge->origin, nodes[best]) != 0) {
                continue;
            }
            target = find_node(nodes, node_count, edge->dest);
            if (target < 0) {
                continue;
            }
            candidate = distances[best] + dom_delay_sec(edge, horizon);
            candidate_hops = hops[best] + 1;
            if (distances[target] < 0 || candidate < distances[target] ||
                (candidate == distances[target] && candidate_hops < hops[target])) {
                distances[target] = candidate;
                hops[target] = candidate_hops;
                previous_node[target] = best;
                previous_edge[target] = i;
            }
        }
    }
    if (distances[dest_index] < 0) {
        return ST_NOT_FOUND;
    }
    cursor = dest_index;
    while (cursor != origin_index) {
        const int edge_index = previous_edge[cursor];
        if (edge_index < 0) {
            return ST_NOT_FOUND;
        }
        path[path_count++] = edge_index;
        cursor = previous_node[cursor];
    }
    for (i = 0; i < path_count / 2; ++i) {
        const int swap = path[i];
        path[i] = path[path_count - i - 1];
        path[path_count - i - 1] = swap;
    }
    pathbuf[0] = '\0';
    for (i = 0; i < path_count; ++i) {
        const Segment *edge = &ordered[path[i]];
        int written;
        if (used >= MAX_LINE - 1) {
            break;
        }
        written = snprintf(pathbuf + used, MAX_LINE - used, "%s%s",
                           i == 0 ? "" : ">", edge->sid);
        if (written < 0) {
            break;
        }
        used += (size_t)written;
        distance += edge->length_m;
    }
    snprintf(line, sizeof(line),
             "ROUTE from=%s to=%s segments=%d time_sec=%" PRId64
             " distance_m=%" PRId64 " path=%s",
             origin, dest, path_count, distances[dest_index], distance, pathbuf);
    resp_add(response, line);
    return ST_OK;
}

StatusCode srch_report(const Registry *registry, const Pairs *pairs, Response *response)
{
    static const char *const allowed[] = {"status", "min_congestion", "sort", "limit"};
    StatusCode status;
    int64_t wanted_status;
    int64_t threshold;
    int64_t limit;
    const char *order;
    Segment all_segments[MAX_SEGMENTS];
    Segment chosen[MAX_SEGMENTS];
    int all_count;
    int chosen_count = 0;
    int shown_count;
    int i;
    response->count = 0;
    status = lex_reject_extra(pairs, allowed, 4);
    if (status != ST_OK) {
        return status;
    }
    status = lex_status(pairs, -1, &wanted_status);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(pairs, "min_congestion", 0, 10000, false, 0, &threshold);
    if (status != ST_OK) {
        return status;
    }
    order = "id";
    for (i = 0; i < pairs->count; ++i) {
        if (strcmp(pairs->items[i].key, "sort") == 0) {
            order = pairs->items[i].value;
        }
    }
    if (strcmp(order, "id") != 0 && strcmp(order, "congestion") != 0 &&
        strcmp(order, "delay") != 0 && strcmp(order, "volume") != 0) {
        return ST_BOUNDS;
    }
    status = lex_int(pairs, "limit", 1, 100, false, 10, &limit);
    if (status != ST_OK) {
        return status;
    }
    all_count = reg_values(registry, all_segments, MAX_SEGMENTS);
    for (i = 0; i < all_count; ++i) {
        if (wanted_status != -1 && all_segments[i].status != wanted_status) {
            continue;
        }
        if (dom_congestion_bps(&all_segments[i], 1) < threshold) {
            continue;
        }
        chosen[chosen_count++] = all_segments[i];
    }
    if (strcmp(order, "id") == 0) {
        qsort(chosen, (size_t)chosen_count, sizeof(Segment), compare_segment_id);
    } else if (strcmp(order, "volume") == 0) {
        qsort(chosen, (size_t)chosen_count, sizeof(Segment), compare_segment_volume);
    } else if (strcmp(order, "delay") == 0) {
        qsort(chosen, (size_t)chosen_count, sizeof(Segment), compare_segment_delay);
    } else {
        qsort(chosen, (size_t)chosen_count, sizeof(Segment), compare_segment_congestion);
    }
    shown_count = limit < chosen_count ? (int)limit : chosen_count;
    met_format_report(response, all_segments, all_count, chosen_count, chosen, shown_count);
    return ST_OK;
}
