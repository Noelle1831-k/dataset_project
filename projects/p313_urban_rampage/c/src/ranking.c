#include "app.h"

static int key_value(const District *node, const char *key) {
    if (strcmp(key, "heat") == 0) {
        return node->heat;
    }
    if (strcmp(key, "crimes") == 0) {
        return node->crimes;
    }
    if (strcmp(key, "crew") == 0) {
        return node->crew;
    }
    return node->level;
}

static bool is_key(const char *key) {
    return strcmp(key, "heat") == 0 || strcmp(key, "crimes") == 0 ||
           strcmp(key, "crew") == 0 || strcmp(key, "level") == 0;
}

static int compare_node(const District *a, const District *b, const char *key) {
    int va = key_value(a, key);
    int vb = key_value(b, key);
    if (va != vb) {
        return va > vb ? -1 : 1;
    }
    if (a->crimes != b->crimes) {
        return a->crimes > b->crimes ? -1 : 1;
    }
    if (a->id != b->id) {
        return a->id < b->id ? -1 : 1;
    }
    return 0;
}

static int sort_nodes(District *nodes, int n, const char *key) {
    int i = 1;
    while (i < n) {
        District cur = nodes[i];
        int j = i - 1;
        while (j >= 0 && compare_node(&nodes[j], &cur, key) > 0) {
            nodes[j + 1] = nodes[j];
            j -= 1;
        }
        nodes[j + 1] = cur;
        i += 1;
    }
    return n;
}

void rank_cmd(World *world, char *tokens[], int ntokens) {
    if (ntokens != 3) {
        printf("ERR RANK_ARGS\n");
        return;
    }
    const char *key = tokens[2];
    if (!is_key(key)) {
        printf("ERR RANK_KEY\n");
        return;
    }
    int k = 0;
    if (!parse_range(tokens[1], 1, 64, &k)) {
        printf("ERR RANK_K\n");
        return;
    }
    District nodes[MAX_DISTRICTS];
    int n = world_ordered(world, nodes, MAX_DISTRICTS);
    sort_nodes(nodes, n, key);
    if (k < n) {
        n = k;
    }
    printf("RANK %d\n", n);
    int pos = 1;
    for (int i = 0; i < n; i += 1) {
        printf("R %d %d %d %d\n", pos, nodes[i].id, key_value(&nodes[i], key), nodes[i].crimes);
        pos += 1;
    }
}
