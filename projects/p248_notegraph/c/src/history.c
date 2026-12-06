#include "app.h"

void history_init(History *history) {
    history->op_count = 0;
    history->saved_count = 0;
}

void history_record(History *history, const Op *op) {
    if (history->op_count >= MAX_HISTORY) {
        return;
    }
    history->ops[history->op_count] = *op;
    history->op_count += 1;
}

void history_undo(Graph *graph, History *history) {
    Op op;
    int i = 0;
    int restored = 0;
    if (history->op_count == 0) {
        printf("ERR NOTHING_TO_UNDO\n");
        return;
    }
    op = history->ops[history->op_count - 1];
    history->op_count -= 1;
    if (strcmp(op.kind, "add_node") == 0) {
        i = 0;
        while (i < graph->edge_count) {
            if (strcmp(graph->edges[i].src, op.id) == 0
                    || strcmp(graph->edges[i].dst, op.id) == 0) {
                graph_remove_edge(graph, graph->edges[i].src, graph->edges[i].dst);
                continue;
            }
            i++;
        }
        graph_remove_node(graph, op.id);
        printf("UNDO NODE %s\n", op.id);
        return;
    }
    if (strcmp(op.kind, "add_edge") == 0) {
        graph_remove_edge(graph, op.src, op.dst);
        printf("UNDO EDGE %s %s\n", op.src, op.dst);
        return;
    }
    if (strcmp(op.kind, "del_edge") == 0) {
        graph_add_edge(graph, op.src, op.dst, op.label, op.weight);
        printf("UNDO DELEDGE %s %s\n", op.src, op.dst);
        return;
    }
    if (strcmp(op.kind, "del_node") == 0) {
        graph_add_node(graph, op.node.id, op.node.title, op.node.color, op.node.weight);
        for (i = op.saved_start; i < op.saved_start + op.saved_count; i++) {
            Edge *edge = &history->saved[i];
            graph_add_edge(graph, edge->src, edge->dst, edge->label, edge->weight);
            restored += 1;
        }
        history->saved_count = op.saved_start;
        printf("UNDO DELNODE %s %d\n", op.id, restored);
        return;
    }
    printf("ERR UNKNOWN_CMD\n");
}
