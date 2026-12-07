#include "common.h"

typedef struct {
    int64_t cost;
    int64_t distance;
    int64_t minutes;
    int seen;
    int settled;
    char path[1024];
} RouteState;

static int node_index(const char nodes[][ID_LEN], int count, const char *id) {
    for (int index = 0; index < count; ++index) {
        if (strcmp(nodes[index], id) == 0) return index;
    }
    return -1;
}

static int add_node(char nodes[][ID_LEN], int *count, const char *id) {
    int found = node_index(nodes, *count, id);
    if (found >= 0) return found;
    snprintf(nodes[*count], ID_LEN, "%s", id);
    *count += 1;
    return *count - 1;
}

static int route_less(int64_t cost, int64_t distance, int64_t minutes,
                      const char *path, const RouteState *state) {
    if (cost != state->cost) return cost < state->cost;
    if (distance != state->distance) return distance < state->distance;
    if (minutes != state->minutes) return minutes < state->minutes;
    return strcmp(path, state->path) < 0;
}

StatusCode ops_register(Registry *registry, const TokenList *args, char *out, size_t cap) {
    KeyValues kv;
    const char *allowed[] = {"id", "from", "to", "distance", "base", "lanes"};
    StatusCode status = lex_parse_kv(args, allowed, 6, &kv);
    if (status != ST_OK) return status;
    char id[ID_LEN], source[ID_LEN], target[ID_LEN];
    if ((status = lex_decode_id(lex_kv_get(&kv, "id"), id)) != ST_OK) return status;
    if ((status = lex_decode_id(lex_kv_get(&kv, "from"), source)) != ST_OK) return status;
    if ((status = lex_decode_id(lex_kv_get(&kv, "to"), target)) != ST_OK) return status;
    int64_t distance, base, lanes;
    if ((status = lex_decode_int(lex_kv_get(&kv, "distance"), 1, 1000000000LL, &distance)) != ST_OK) return status;
    if ((status = lex_decode_int(lex_kv_get(&kv, "base"), 1, 1000000LL, &base)) != ST_OK) return status;
    if ((status = lex_decode_int(lex_kv_get(&kv, "lanes"), 1, 20, &lanes)) != ST_OK) return status;
    Road road;
    status = dom_build(&road, id, source, target, distance, base, lanes);
    if (status != ST_OK) return status;
    status = reg_add(registry, &road);
    if (status != ST_OK) return status;
    snprintf(out, cap, "OK REGISTER id=%s", id);
    return ST_OK;
}

StatusCode ops_update(Registry *registry, const TokenList *args, char *out, size_t cap) {
    KeyValues kv;
    const char *allowed[] = {"id", "flow", "accidents", "closed"};
    StatusCode status = lex_parse_kv(args, allowed, 4, &kv);
    if (status != ST_OK) return status;
    char id[ID_LEN];
    if ((status = lex_decode_id(lex_kv_get(&kv, "id"), id)) != ST_OK) return status;
    Road *road = reg_find(registry, id);
    if (road == NULL) return ST_NOT_FOUND;
    int64_t flow, accidents, closed;
    if ((status = lex_decode_int(lex_kv_get(&kv, "flow"), 0, 1000000000LL, &flow)) != ST_OK) return status;
    if ((status = lex_decode_int(lex_kv_get(&kv, "accidents"), 0, 100, &accidents)) != ST_OK) return status;
    if ((status = lex_decode_int(lex_kv_get(&kv, "closed"), 0, 1, &closed)) != ST_OK) return status;
    road->flow = flow;
    road->accidents = accidents;
    road->closed = (int)closed;
    snprintf(out, cap, "OK UPDATE id=%s congestion_bps=%" PRId64 " minutes=%" PRId64 " alert=%s",
             road->id, dom_congestion(road), dom_minutes(road), dom_alert(road));
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, const TokenList *args, char *out, size_t cap) {
    if (args->count != 1) return ST_SYNTAX;
    char id[ID_LEN];
    StatusCode status = lex_decode_id(args->items[0], id);
    if (status != ST_OK) return status;
    status = reg_remove(registry, id);
    if (status != ST_OK) return status;
    snprintf(out, cap, "OK REMOVE id=%s", id);
    return ST_OK;
}

int64_t ops_edge_cost(const Road *road, TravelMode mode) {
    if (mode == MODE_SHORTEST) return road->distance;
    if (mode == MODE_BALANCED) return road->distance / 10 + dom_minutes(road) * 3;
    return dom_minutes(road);
}

StatusCode ops_route(Registry *registry, const TokenList *args, char *out, size_t cap) {
    KeyValues kv;
    const char *allowed[] = {"from", "to", "mode"};
    StatusCode status = lex_parse_kv(args, allowed, 3, &kv);
    if (status != ST_OK) return status;
    char start[ID_LEN], goal[ID_LEN];
    TravelMode mode;
    if ((status = lex_decode_id(lex_kv_get(&kv, "from"), start)) != ST_OK) return status;
    if ((status = lex_decode_id(lex_kv_get(&kv, "to"), goal)) != ST_OK) return status;
    if ((status = lex_decode_mode(lex_kv_get(&kv, "mode"), &mode)) != ST_OK) return status;
    if (strcmp(start, goal) == 0) {
        snprintf(out, cap, "OK ROUTE mode=%s cost=0 distance=0 minutes=0 roads=-", mode_name(mode));
        return ST_OK;
    }
    int capacity = registry->count * 2 + 1;
    char (*nodes)[ID_LEN] = calloc((size_t)capacity, ID_LEN);
    RouteState *states = calloc((size_t)capacity, sizeof(RouteState));
    if (nodes == NULL || states == NULL) {
        free(nodes);
        free(states);
        return ST_EMPTY;
    }
    int nodes_count = 0;
    for (int index = 0; index < registry->count; ++index) {
        add_node(nodes, &nodes_count, registry->items[index].source);
        add_node(nodes, &nodes_count, registry->items[index].target);
    }
    int start_index = node_index(nodes, nodes_count, start);
    int goal_index = node_index(nodes, nodes_count, goal);
    if (start_index < 0 || goal_index < 0) {
        free(nodes);
        free(states);
        return ST_NO_ROUTE;
    }
    states[start_index].seen = 1;
    for (int step = 0; step < nodes_count; ++step) {
        int best = -1;
        for (int index = 0; index < nodes_count; ++index) {
            if (!states[index].seen || states[index].settled) continue;
            if (best < 0 || route_less(states[index].cost, states[index].distance,
                                       states[index].minutes, states[index].path, &states[best])) {
                best = index;
            }
        }
        if (best < 0) break;
        states[best].settled = 1;
        if (best == goal_index) {
            snprintf(out, cap, "OK ROUTE mode=%s cost=%" PRId64 " distance=%" PRId64
                     " minutes=%" PRId64 " roads=%s", mode_name(mode), states[best].cost,
                     states[best].distance, states[best].minutes,
                     states[best].path[0] == '\0' ? "-" : states[best].path);
            free(nodes);
            free(states);
            return ST_OK;
        }
        for (int index = 0; index < registry->count; ++index) {
            Road *road = &registry->items[index];
            if (road->closed || strcmp(road->source, nodes[best]) != 0) continue;
            int target = node_index(nodes, nodes_count, road->target);
            if (target < 0 || states[target].settled) continue;
            int64_t cost = states[best].cost + ops_edge_cost(road, mode);
            int64_t distance = states[best].distance + road->distance;
            int64_t minutes = states[best].minutes + dom_minutes(road);
            char path[1024];
            if (states[best].path[0] == '\0') snprintf(path, sizeof(path), "%s", road->id);
            else snprintf(path, sizeof(path), "%s|%s", states[best].path, road->id);
            if (!states[target].seen ||
                route_less(cost, distance, minutes, path, &states[target])) {
                states[target].seen = 1;
                states[target].cost = cost;
                states[target].distance = distance;
                states[target].minutes = minutes;
                snprintf(states[target].path, sizeof(states[target].path), "%s", path);
            }
        }
    }
    free(nodes);
    free(states);
    return ST_NO_ROUTE;
}
