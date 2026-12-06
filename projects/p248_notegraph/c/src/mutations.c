#include "app.h"

void cmd_node(Graph *graph, History *history, char args[][TOKEN_LEN], int argc) {
    long long weight = 0;
    Op op;
    if (argc != 4) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (!valid_id(args[0]) || !valid_title(args[1]) || !valid_color(args[2])) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (!clamp_int(args[3], 0, 1000, &weight)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (graph_find_node(graph, args[0]) >= 0) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (!graph_add_node(graph, args[0], args[1], args[2], weight)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    memset(&op, 0, sizeof(op));
    snprintf(op.kind, sizeof(op.kind), "add_node");
    snprintf(op.id, sizeof(op.id), "%s", args[0]);
    op.saved_count = 0;
    op.saved_start = history->saved_count;
    history_record(history, &op);
    printf("OK NODE %s\n", args[0]);
    printf("NODE %s %s %s %lld\n", args[0], args[1], args[2], weight);
}

void cmd_edge(Graph *graph, History *history, char args[][TOKEN_LEN], int argc) {
    long long weight = 0;
    Op op;
    if (argc != 4) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (!valid_id(args[0]) || !valid_id(args[1]) || !valid_label(args[2])) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (!clamp_int(args[3], 1, 1000, &weight)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (strcmp(args[0], args[1]) == 0) {
        printf("ERR SELF_EDGE\n");
        return;
    }
    if (graph_find_node(graph, args[0]) < 0 || graph_find_node(graph, args[1]) < 0) {
        printf("ERR NO_NODE\n");
        return;
    }
    if (graph_find_edge(graph, args[0], args[1]) >= 0) {
        printf("ERR DUP_EDGE\n");
        return;
    }
    if (!graph_add_edge(graph, args[0], args[1], args[2], weight)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    memset(&op, 0, sizeof(op));
    snprintf(op.kind, sizeof(op.kind), "add_edge");
    snprintf(op.src, sizeof(op.src), "%s", args[0]);
    snprintf(op.dst, sizeof(op.dst), "%s", args[1]);
    op.saved_count = 0;
    op.saved_start = history->saved_count;
    history_record(history, &op);
    printf("OK EDGE %s %s\n", args[0], args[1]);
    printf("EDGE %s %s %s %lld\n", args[0], args[1], args[2], weight);
}

void cmd_delnode(Graph *graph, History *history, char args[][TOKEN_LEN], int argc) {
    int at = -1;
    int i = 0;
    Op op;
    if (argc != 1) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (!valid_id(args[0])) {
        printf("ERR BAD_ARG\n");
        return;
    }
    at = graph_find_node(graph, args[0]);
    if (at < 0) {
        printf("ERR NO_NODE\n");
        return;
    }
    memset(&op, 0, sizeof(op));
    snprintf(op.kind, sizeof(op.kind), "del_node");
    snprintf(op.id, sizeof(op.id), "%s", args[0]);
    op.node = graph->nodes[at];
    op.saved_start = history->saved_count;
    op.saved_count = 0;
    i = 0;
    while (i < graph->edge_count) {
        Edge *edge = &graph->edges[i];
        if (strcmp(edge->src, args[0]) == 0 || strcmp(edge->dst, args[0]) == 0) {
            if (history->saved_count < MAX_SAVED_EDGES) {
                history->saved[history->saved_count] = *edge;
                history->saved_count += 1;
                op.saved_count += 1;
            }
            graph_remove_edge(graph, edge->src, edge->dst);
            continue;
        }
        i++;
    }
    graph_remove_node(graph, args[0]);
    history_record(history, &op);
    printf("OK DELNODE %s %d\n", args[0], op.saved_count);
}

void cmd_deledge(Graph *graph, History *history, char args[][TOKEN_LEN], int argc) {
    int at = -1;
    Op op;
    if (argc != 2) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (!valid_id(args[0]) || !valid_id(args[1])) {
        printf("ERR BAD_ARG\n");
        return;
    }
    at = graph_find_edge(graph, args[0], args[1]);
    if (at < 0) {
        printf("ERR NO_EDGE\n");
        return;
    }
    memset(&op, 0, sizeof(op));
    snprintf(op.kind, sizeof(op.kind), "del_edge");
    snprintf(op.src, sizeof(op.src), "%s", graph->edges[at].src);
    snprintf(op.dst, sizeof(op.dst), "%s", graph->edges[at].dst);
    snprintf(op.label, sizeof(op.label), "%s", graph->edges[at].label);
    op.weight = graph->edges[at].weight;
    op.saved_start = history->saved_count;
    op.saved_count = 0;
    graph_remove_edge(graph, args[0], args[1]);
    history_record(history, &op);
    printf("OK DELEDGE %s %s\n", args[0], args[1]);
}
