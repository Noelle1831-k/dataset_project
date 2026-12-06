#include "app.h"

static int component_count(Graph *graph) {
    bool seen[MAX_NODES];
    int queue[MAX_NODES];
    int total = 0;
    int i = 0;
    for (i = 0; i < graph->node_count; i++) {
        seen[i] = false;
    }
    for (i = 0; i < graph->node_count; i++) {
        int head = 0;
        int tail = 0;
        int cur = 0;
        if (seen[i]) {
            continue;
        }
        total += 1;
        queue[tail] = i;
        tail++;
        seen[i] = true;
        while (head < tail) {
            int j = 0;
            cur = queue[head];
            head++;
            for (j = 0; j < graph->edge_count; j++) {
                int other = -1;
                if (strcmp(graph->edges[j].src, graph->nodes[cur].id) == 0) {
                    other = graph_find_node(graph, graph->edges[j].dst);
                } else if (strcmp(graph->edges[j].dst, graph->nodes[cur].id) == 0) {
                    other = graph_find_node(graph, graph->edges[j].src);
                }
                if (other >= 0 && !seen[other]) {
                    seen[other] = true;
                    queue[tail] = other;
                    tail++;
                }
            }
        }
    }
    return total;
}

static long long median_weight(Graph *graph) {
    long long weights[MAX_NODES];
    int i = 0;
    int j = 0;
    if (graph->node_count == 0) {
        return 0;
    }
    for (i = 0; i < graph->node_count; i++) {
        weights[i] = graph->nodes[i].weight;
    }
    for (i = 1; i < graph->node_count; i++) {
        long long key = weights[i];
        j = i - 1;
        while (j >= 0 && weights[j] > key) {
            weights[j + 1] = weights[j];
            j--;
        }
        weights[j + 1] = key;
    }
    if (graph->node_count % 2 == 1) {
        return weights[graph->node_count / 2];
    }
    return (weights[graph->node_count / 2 - 1] + weights[graph->node_count / 2]) / 2;
}

void print_stats(Graph *graph, char args[][TOKEN_LEN], int argc) {
    long long total = 0;
    long long mean = 0;
    long long median = 0;
    int isolated = 0;
    int maxIndeg = 0;
    int i = 0;
    (void)args;
    if (argc != 0) {
        printf("ERR BAD_ARG\n");
        return;
    }
    for (i = 0; i < graph->node_count; i++) {
        int indeg = 0;
        total += graph->nodes[i].weight;
        if (graph_degree(graph, graph->nodes[i].id) == 0) {
            isolated += 1;
        }
        indeg = graph_indegree(graph, graph->nodes[i].id);
        if (indeg > maxIndeg) {
            maxIndeg = indeg;
        }
    }
    mean = 0;
    if (graph->node_count > 0) {
        mean = total / (long long)graph->node_count;
    }
    median = median_weight(graph);
    printf("STATS nodes=%d edges=%d total_weight=%lld mean=%lld median=%lld components=%d isolated=%d max_indegree=%d\n",
           graph->node_count, graph->edge_count, total, mean, median,
           component_count(graph), isolated, maxIndeg);
}
