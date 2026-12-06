#include "app.h"

#define INF_COST 4000000000000000000LL

typedef struct {
    long long cost;
    int hops;
    int prev;
} State;

static int chain_of(const State *state, int node, int *ids) {
    int len = 0;
    int cur = node;
    int i = 0;
    while (cur >= 0) {
        ids[len] = cur;
        len++;
        cur = state[cur].prev;
    }
    for (i = 0; i < len / 2; i++) {
        int tmp = ids[i];
        ids[i] = ids[len - 1 - i];
        ids[len - 1 - i] = tmp;
    }
    return len;
}

static int chain_cmp(Graph *graph, const int *left, int llen, const int *right, int rlen) {
    int i = 0;
    for (i = 0; i < llen && i < rlen; i++) {
        int cmp = strcmp(graph->nodes[left[i]].id, graph->nodes[right[i]].id);
        if (cmp != 0) {
            return cmp < 0 ? -1 : 1;
        }
    }
    if (llen == rlen) {
        return 0;
    }
    return llen < rlen ? -1 : 1;
}

static bool key_better(Graph *graph, const State *state, int left, int right) {
    int idsA[MAX_NODES];
    int idsB[MAX_NODES];
    int llen = 0;
    int rlen = 0;
    if (state[left].cost != state[right].cost) {
        return state[left].cost < state[right].cost;
    }
    if (state[left].hops != state[right].hops) {
        return state[left].hops < state[right].hops;
    }
    llen = chain_of(state, left, idsA);
    rlen = chain_of(state, right, idsB);
    return chain_cmp(graph, idsA, llen, idsB, rlen) < 0;
}

void print_path(Graph *graph, char args[][TOKEN_LEN], int argc) {
    State state[MAX_NODES];
    bool visited[MAX_NODES];
    int ids[MAX_NODES];
    int srcAt = -1;
    int dstAt = -1;
    int i = 0;
    int j = 0;
    int pick = -1;
    int plen = 0;
    if (argc != 2 || !valid_id(args[0]) || !valid_id(args[1])) {
        printf("ERR BAD_ARG\n");
        return;
    }
    srcAt = graph_find_node(graph, args[0]);
    dstAt = graph_find_node(graph, args[1]);
    if (srcAt < 0 || dstAt < 0) {
        printf("ERR NO_NODE\n");
        return;
    }
    if (srcAt == dstAt) {
        printf("PATH 0 0 %s\n", args[0]);
        return;
    }
    for (i = 0; i < graph->node_count; i++) {
        state[i].cost = INF_COST;
        state[i].hops = 0;
        state[i].prev = -1;
        visited[i] = false;
    }
    state[srcAt].cost = 0;
    for (;;) {
        pick = -1;
        for (i = 0; i < graph->node_count; i++) {
            if (visited[i] || state[i].cost >= INF_COST) {
                continue;
            }
            if (pick < 0 || key_better(graph, state, i, pick)) {
                pick = i;
            }
        }
        if (pick < 0) {
            break;
        }
        visited[pick] = true;
        if (pick == dstAt) {
            break;
        }
        for (j = 0; j < graph->edge_count; j++) {
            int nxt = -1;
            long long candCost = 0;
            int candHops = 0;
            bool improve = false;
            if (strcmp(graph->edges[j].src, graph->nodes[pick].id) != 0) {
                continue;
            }
            nxt = graph_find_node(graph, graph->edges[j].dst);
            if (nxt < 0 || visited[nxt]) {
                continue;
            }
            candCost = state[pick].cost + graph->edges[j].weight;
            candHops = state[pick].hops + 1;
            if (candCost < state[nxt].cost) {
                improve = true;
            } else if (candCost == state[nxt].cost && candHops < state[nxt].hops) {
                improve = true;
            } else if (candCost == state[nxt].cost && candHops == state[nxt].hops) {
                int idsA[MAX_NODES];
                int idsB[MAX_NODES];
                int llen = chain_of(state, pick, idsA);
                int rlen = chain_of(state, nxt, idsB);
                idsA[llen] = nxt;
                llen++;
                if (chain_cmp(graph, idsA, llen, idsB, rlen) < 0) {
                    improve = true;
                }
            }
            if (improve) {
                state[nxt].cost = candCost;
                state[nxt].hops = candHops;
                state[nxt].prev = pick;
            }
        }
    }
    if (state[dstAt].cost >= INF_COST) {
        printf("ERR NO_PATH\n");
        return;
    }
    printf("PATH %d %lld", state[dstAt].hops, state[dstAt].cost);
    plen = chain_of(state, dstAt, ids);
    for (i = 0; i < plen; i++) {
        printf(" %s", graph->nodes[ids[i]].id);
    }
    printf("\n");
}
