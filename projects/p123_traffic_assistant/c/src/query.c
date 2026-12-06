#include "app.h"

long long edge_cost(const Road *road, const char *mode) {
    long long missing = 10000 - road->quality;
    if (strcmp(mode, "fast") == 0) {
        return road->length * 10 + road->flow / 50 + road->accident * 600 + missing / 10;
    }
    if (strcmp(mode, "safe") == 0) {
        return road->length * 12 + road->flow / 100 + road->accident * 3000 + missing * 3;
    }
    return road->length * 8 + road->flow / 30 + road->accident * 1500 + missing * 2;
}

static int node_index(char nodes[][ID_SIZE], int count, const char *name) {
    int index;
    for (index = 0; index < count; index += 1) {
        if (strcmp(nodes[index], name) == 0) {
            return index;
        }
    }
    return -1;
}

int route_cost(State *state, const char *start, const char *finish,
               const char *mode, long long *result) {
    char nodes[MAX_NODES][ID_SIZE];
    long long distances[MAX_NODES];
    int node_count = 0;
    int index;
    int iteration;
    int start_index;
    int finish_index;
    const long long infinity = LLONG_MAX / 4;
    for (index = 0; index < MAX_ROADS; index += 1) {
        Road *road = &state->roads[index];
        if (!road->used) {
            continue;
        }
        if (node_index(nodes, node_count, road->a) < 0) {
            strncpy(nodes[node_count], road->a, ID_SIZE - 1);
            nodes[node_count][ID_SIZE - 1] = '\0';
            node_count += 1;
        }
        if (node_index(nodes, node_count, road->b) < 0) {
            strncpy(nodes[node_count], road->b, ID_SIZE - 1);
            nodes[node_count][ID_SIZE - 1] = '\0';
            node_count += 1;
        }
    }
    start_index = node_index(nodes, node_count, start);
    finish_index = node_index(nodes, node_count, finish);
    if (start_index < 0 || finish_index < 0) {
        return 0;
    }
    for (index = 0; index < node_count; index += 1) {
        distances[index] = infinity;
    }
    distances[start_index] = 0;
    for (iteration = 0; iteration < node_count; iteration += 1) {
        int changed = 0;
        for (index = 0; index < MAX_ROADS; index += 1) {
            Road *road = &state->roads[index];
            int left;
            int right;
            long long weight;
            if (!road->used) {
                continue;
            }
            left = node_index(nodes, node_count, road->a);
            right = node_index(nodes, node_count, road->b);
            weight = edge_cost(road, mode);
            if (distances[left] != infinity && distances[left] + weight < distances[right]) {
                distances[right] = distances[left] + weight;
                changed = 1;
            }
            if (distances[right] != infinity && distances[right] + weight < distances[left]) {
                distances[left] = distances[right] + weight;
                changed = 1;
            }
        }
        if (!changed) {
            break;
        }
    }
    if (distances[finish_index] == infinity) {
        return 0;
    }
    *result = distances[finish_index];
    return 1;
}

void command_route(State *state, int argc, char **args, Output *out) {
    char mode[8];
    size_t index;
    long long cost = 0;
    if (!exact_args(argc, 3)) {
        output_add(out, "ERR ARGS");
        return;
    }
    if (!valid_id(args[0]) || !valid_id(args[1])) {
        output_add(out, "ERR ID");
        return;
    }
    if (strlen(args[2]) >= sizeof(mode)) {
        output_add(out, "ERR MODE");
        return;
    }
    strncpy(mode, args[2], sizeof(mode) - 1);
    mode[sizeof(mode) - 1] = '\0';
    for (index = 0; mode[index] != '\0'; index += 1) {
        if (mode[index] >= 'A' && mode[index] <= 'Z') {
            mode[index] = mode[index] - 'A' + 'a';
        }
    }
    if (strcmp(mode, "fast") != 0 && strcmp(mode, "safe") != 0 &&
        strcmp(mode, "eco") != 0) {
        output_add(out, "ERR MODE");
        return;
    }
    if (!node_exists(state, args[0]) || !node_exists(state, args[1])) {
        output_add(out, "ERR UNKNOWN_NODE");
        return;
    }
    if (strcmp(args[0], args[1]) == 0) {
        output_add(out, "ROUTE 0");
        return;
    }
    if (!route_cost(state, args[0], args[1], mode, &cost)) {
        output_add(out, "ERR NO_ROUTE");
        return;
    }
    output_format(out, "ROUTE %lld", cost);
}

void format_road(const Road *road, char *buffer, size_t size) {
    snprintf(buffer, size, "ROAD %s %s %s %lld %lld %lld %lld",
             road->id, road->a, road->b, road->length, road->quality,
             road->flow, road->accident);
}

void command_list(State *state, int argc, char **args, Output *out) {
    Road *rows[MAX_ROADS];
    char line[MAX_OUT_LEN];
    int count;
    int index;
    if (argc > 1) {
        output_add(out, "ERR ARGS");
        return;
    }
    if (argc == 0) {
        count = road_collect(state, rows);
    } else {
        if (!valid_id(args[0])) {
            output_add(out, "ERR ID");
            return;
        }
        count = road_incident(state, args[0], rows);
    }
    for (index = 0; index < count; index += 1) {
        format_road(rows[index], line, sizeof(line));
        output_add(out, line);
    }
    output_add(out, "END");
}
