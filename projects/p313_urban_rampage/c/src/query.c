#include "app.h"

void print_row(const District *node) {
    printf("D %d %s %d %d %d %d\n", node->id, node->name, node->heat,
           node->crew, node->crimes, node->level);
}

static void print_listing(District *hits, int n) {
    printf("LIST %d\n", n);
    for (int i = 0; i < n; i += 1) {
        print_row(&hits[i]);
    }
}

static void query_id(World *world, char *tokens[], int ntokens) {
    if (ntokens != 3) {
        printf("ERR QUERY_ARGS\n");
        return;
    }
    int id = 0;
    if (!parse_range(tokens[2], 1, 1000000, &id)) {
        printf("ERR RANGE\n");
        return;
    }
    District *node = world_find(world, id);
    if (node == NULL) {
        printf("ERR NO_ID\n");
        return;
    }
    print_row(node);
}

static void query_name(World *world, char *tokens[], int ntokens) {
    if (ntokens != 3) {
        printf("ERR QUERY_ARGS\n");
        return;
    }
    District *node = world_find_by_name(world, tokens[2]);
    if (node == NULL) {
        printf("ERR NO_ID\n");
        return;
    }
    print_row(node);
}

static void query_heat(World *world, char *tokens[], int ntokens) {
    if (ntokens != 4) {
        printf("ERR QUERY_ARGS\n");
        return;
    }
    int lo = 0;
    int hi = 0;
    if (!parse_range(tokens[2], 0, MAX_HEAT, &lo)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!parse_range(tokens[3], 0, MAX_HEAT, &hi)) {
        printf("ERR RANGE\n");
        return;
    }
    if (lo > hi) {
        printf("ERR RANGE\n");
        return;
    }
    District nodes[MAX_DISTRICTS];
    District hits[MAX_DISTRICTS];
    int n = world_ordered(world, nodes, MAX_DISTRICTS);
    int count = 0;
    for (int i = 0; i < n; i += 1) {
        if (nodes[i].heat >= lo && nodes[i].heat <= hi) {
            hits[count] = nodes[i];
            count += 1;
        }
    }
    print_listing(hits, count);
}

static void query_crimes(World *world, char *tokens[], int ntokens) {
    if (ntokens != 3) {
        printf("ERR QUERY_ARGS\n");
        return;
    }
    int minimum = 0;
    if (!parse_range(tokens[2], 0, MAX_CRIMES, &minimum)) {
        printf("ERR RANGE\n");
        return;
    }
    District nodes[MAX_DISTRICTS];
    District hits[MAX_DISTRICTS];
    int n = world_ordered(world, nodes, MAX_DISTRICTS);
    int count = 0;
    int i = 0;
    while (i < n) {
        if (nodes[i].crimes >= minimum) {
            hits[count] = nodes[i];
            count += 1;
        }
        i += 1;
    }
    print_listing(hits, count);
}

static void query_level(World *world, char *tokens[], int ntokens) {
    if (ntokens != 3) {
        printf("ERR QUERY_ARGS\n");
        return;
    }
    int level = 0;
    if (!parse_range(tokens[2], 1, MAX_LEVEL, &level)) {
        printf("ERR RANGE\n");
        return;
    }
    District nodes[MAX_DISTRICTS];
    District hits[MAX_DISTRICTS];
    int n = world_ordered(world, nodes, MAX_DISTRICTS);
    int count = 0;
    for (int i = 0; i < n; i += 1) {
        if (nodes[i].level == level) {
            hits[count] = nodes[i];
            count += 1;
        }
    }
    print_listing(hits, count);
}

void query_dispatch(World *world, char *tokens[], int ntokens) {
    if (ntokens < 2) {
        printf("ERR QUERY_ARGS\n");
        return;
    }
    const char *mode = tokens[1];
    if (strcmp(mode, "id") == 0) {
        query_id(world, tokens, ntokens);
    } else if (strcmp(mode, "name") == 0) {
        query_name(world, tokens, ntokens);
    } else if (strcmp(mode, "heat") == 0) {
        query_heat(world, tokens, ntokens);
    } else if (strcmp(mode, "crimes") == 0) {
        query_crimes(world, tokens, ntokens);
    } else if (strcmp(mode, "level") == 0) {
        query_level(world, tokens, ntokens);
    } else {
        printf("ERR QUERY_MODE\n");
    }
}
