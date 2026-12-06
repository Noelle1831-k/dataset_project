#include "app.h"

int graph_find_node(Graph *graph, const char *id) {
    int i = 0;
    for (i = 0; i < graph->node_count; i++) {
        if (strcmp(graph->nodes[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

int graph_find_edge(Graph *graph, const char *src, const char *dst) {
    int i = 0;
    for (i = 0; i < graph->edge_count; i++) {
        if (strcmp(graph->edges[i].src, src) == 0 && strcmp(graph->edges[i].dst, dst) == 0) {
            return i;
        }
    }
    return -1;
}

bool graph_add_node(Graph *graph, const char *id, const char *title,
                    const char *color, long long weight) {
    Node *node = NULL;
    if (graph->node_count >= MAX_NODES) {
        return false;
    }
    node = &graph->nodes[graph->node_count];
    snprintf(node->id, sizeof(node->id), "%s", id);
    snprintf(node->title, sizeof(node->title), "%s", title);
    snprintf(node->color, sizeof(node->color), "%s", color);
    node->weight = weight;
    graph->node_count += 1;
    return true;
}

bool graph_add_edge(Graph *graph, const char *src, const char *dst,
                    const char *label, long long weight) {
    Edge *edge = NULL;
    if (graph->edge_count >= MAX_EDGES) {
        return false;
    }
    edge = &graph->edges[graph->edge_count];
    snprintf(edge->src, sizeof(edge->src), "%s", src);
    snprintf(edge->dst, sizeof(edge->dst), "%s", dst);
    snprintf(edge->label, sizeof(edge->label), "%s", label);
    edge->weight = weight;
    graph->edge_count += 1;
    return true;
}

bool graph_remove_node(Graph *graph, const char *id) {
    int at = graph_find_node(graph, id);
    int i = 0;
    if (at < 0) {
        return false;
    }
    for (i = at; i + 1 < graph->node_count; i++) {
        graph->nodes[i] = graph->nodes[i + 1];
    }
    graph->node_count -= 1;
    return true;
}

bool graph_remove_edge(Graph *graph, const char *src, const char *dst) {
    int at = graph_find_edge(graph, src, dst);
    int i = 0;
    if (at < 0) {
        return false;
    }
    for (i = at; i + 1 < graph->edge_count; i++) {
        graph->edges[i] = graph->edges[i + 1];
    }
    graph->edge_count -= 1;
    return true;
}

int graph_indegree(Graph *graph, const char *id) {
    int i = 0;
    int total = 0;
    for (i = 0; i < graph->edge_count; i++) {
        if (strcmp(graph->edges[i].dst, id) == 0) {
            total += 1;
        }
    }
    return total;
}

int graph_degree(Graph *graph, const char *id) {
    int i = 0;
    int total = 0;
    for (i = 0; i < graph->edge_count; i++) {
        if (strcmp(graph->edges[i].src, id) == 0 || strcmp(graph->edges[i].dst, id) == 0) {
            total += 1;
        }
    }
    return total;
}
