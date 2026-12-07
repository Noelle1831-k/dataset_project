#include "app.h"

static int compare_ids(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static void print_node(const Node *node) {
    printf("NODE %d %s %d %d %d %d\n", node->id, node->name, node->cost,
           node->power, node->prereq, node->learned ? 1 : 0);
}

static void sort_ready(Store *state, int *ids, int count) {
    int index;
    for (index = 1; index < count; index++) {
        int current_id = ids[index];
        Node *current = store_find(state, current_id);
        int cursor = index - 1;
        while (cursor >= 0) {
            Node *before = store_find(state, ids[cursor]);
            if (current == NULL || before == NULL) {
                break;
            }
            if (before->cost < current->cost) {
                break;
            }
            if (before->cost == current->cost && before->id < current->id) {
                break;
            }
            ids[cursor + 1] = ids[cursor];
            cursor--;
        }
        ids[cursor + 1] = current_id;
    }
}

static int collect_all(Store *state, int *ids) {
    int index;
    for (index = 0; index < state->node_count; index++) {
        ids[index] = state->nodes[index].id;
    }
    qsort(ids, (size_t)state->node_count, sizeof(int), compare_ids);
    return state->node_count;
}

static int collect_learned(Store *state, int *ids) {
    int index;
    int count = 0;
    for (index = 0; index < state->node_count; index++) {
        if (state->nodes[index].learned) {
            ids[count] = state->nodes[index].id;
            count++;
        }
    }
    qsort(ids, (size_t)count, sizeof(int), compare_ids);
    return count;
}

static int collect_cost(Store *state, int low, int high, int *ids) {
    int index;
    int count = 0;
    for (index = 0; index < state->node_count; index++) {
        if (state->nodes[index].cost >= low && state->nodes[index].cost <= high) {
            ids[count] = state->nodes[index].id;
            count++;
        }
    }
    qsort(ids, (size_t)count, sizeof(int), compare_ids);
    return count;
}

static int collect_name(Store *state, const char *text, int *ids) {
    int index;
    int count = 0;
    for (index = 0; index < state->node_count; index++) {
        if (strstr(state->nodes[index].name, text) != NULL) {
            ids[count] = state->nodes[index].id;
            count++;
        }
    }
    qsort(ids, (size_t)count, sizeof(int), compare_ids);
    return count;
}

static void print_list(Store *state, const int *ids, int count) {
    int index;
    for (index = 0; index < count; index++) {
        Node *node = store_find(state, ids[index]);
        if (node != NULL) {
            print_node(node);
        }
    }
    if (count == 0) {
        printf("EMPTY\n");
    }
}

int query_execute(Store *state, char *args[], int arg_count) {
    int ids[MAX_NODES];
    int count;
    int index;
    if (arg_count == 0 || args[0] == NULL) {
        return 1;
    }
    if (strcmp(args[0], "ALL") == 0) {
        if (arg_count != 1) {
            return 1;
        }
        count = collect_all(state, ids);
        print_list(state, ids, count);
    } else if (strcmp(args[0], "LEARNED") == 0) {
        if (arg_count != 1) {
            return 1;
        }
        count = collect_learned(state, ids);
        print_list(state, ids, count);
    } else if (strcmp(args[0], "READY") == 0) {
        if (arg_count != 1) {
            return 1;
        }
        count = mutations_ready(state, ids);
        sort_ready(state, ids, count);
        print_list(state, ids, count);
    } else if (strcmp(args[0], "NAME") == 0) {
        if (arg_count != 2) {
            return 1;
        }
        count = collect_name(state, args[1], ids);
        print_list(state, ids, count);
    } else if (strcmp(args[0], "COST") == 0) {
        int low;
        int high;
        if (arg_count != 3) {
            return 1;
        }
        if (!parser_range(args[1], 0, 1000000, &low)) {
            return 1;
        }
        if (!parser_range(args[2], 0, 1000000, &high)) {
            return 1;
        }
        if (low > high) {
            return 1;
        }
        count = collect_cost(state, low, high, ids);
        print_list(state, ids, count);
    } else if (strcmp(args[0], "TOP") == 0) {
        int limit;
        if (arg_count != 2) {
            return 1;
        }
        if (!parser_range(args[1], 0, 1000000000, &limit)) {
            return 1;
        }
        count = ranking_learned(state, ids, limit);
        for (index = 0; index < count; index++) {
            Node *node = store_find(state, ids[index]);
            printf("RANK %d %d %s %d %d\n", index + 1, node->id, node->name,
                   node->power, node->cost);
        }
        if (count == 0) {
            printf("EMPTY\n");
        }
    } else {
        return 2;
    }
    return 0;
}
