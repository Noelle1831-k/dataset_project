#include "app.h"

static int precedes(Graph *graph, int left, int right) {
    int li = graph_indegree(graph, graph->nodes[left].id);
    int ri = graph_indegree(graph, graph->nodes[right].id);
    int cmp = 0;
    if (li != ri) {
        return li > ri ? -1 : 1;
    }
    if (graph->nodes[left].weight != graph->nodes[right].weight) {
        return graph->nodes[left].weight > graph->nodes[right].weight ? -1 : 1;
    }
    cmp = strcmp(graph->nodes[left].id, graph->nodes[right].id);
    if (cmp == 0) {
        return 0;
    }
    return cmp < 0 ? -1 : 1;
}

void print_top(Graph *graph, char args[][TOKEN_LEN], int argc) {
    long long k = 0;
    int ids[MAX_NODES];
    int i = 0;
    int j = 0;
    int limit = 0;
    if (argc != 1) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (!parse_int(args[0], &k)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (k <= 0) {
        printf("ERR BAD_K\n");
        return;
    }
    if (graph->node_count == 0) {
        printf("EMPTY\n");
        return;
    }
    for (i = 0; i < graph->node_count; i++) {
        ids[i] = i;
    }
    for (i = 1; i < graph->node_count; i++) {
        int key = ids[i];
        j = i - 1;
        while (j >= 0 && precedes(graph, ids[j], key) > 0) {
            ids[j + 1] = ids[j];
            j--;
        }
        ids[j + 1] = key;
    }
    limit = graph->node_count;
    if (k < (long long)limit) {
        limit = (int)k;
    }
    for (i = 0; i < limit; i++) {
        int at = ids[i];
        printf("RANK %d %s %d %lld\n", i + 1, graph->nodes[at].id,
               graph_indegree(graph, graph->nodes[at].id), graph->nodes[at].weight);
    }
}
