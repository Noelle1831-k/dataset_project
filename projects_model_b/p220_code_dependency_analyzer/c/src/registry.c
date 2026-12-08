#include "common.h"

static void adj_reserve(AdjName **arr, int *cap, int need)
{
    if (need <= *cap) {
        return;
    }
    int grown = *cap == 0 ? 4 : *cap;
    while (grown < need) {
        grown *= 2;
    }
    AdjName *fresh = (AdjName *)realloc(*arr, (size_t)grown * sizeof(AdjName));
    if (fresh == NULL) {
        return;
    }
    *arr = fresh;
    *cap = grown;
}

static void adj_push(AdjName **arr, int *n, int *cap, const char *name)
{
    adj_reserve(arr, cap, *n + 1);
    if (*n >= *cap) {
        return;
    }
    snprintf((*arr)[*n], MOD_NAME_MAX, "%s", name);
    *n += 1;
}

static bool adj_remove(AdjName *arr, int *n, const char *name)
{
    for (int i = 0; i < *n; i += 1) {
        if (strcmp(arr[i], name) != 0) {
            continue;
        }
        for (int j = i; j + 1 < *n; j += 1) {
            memcpy(arr[j], arr[j + 1], MOD_NAME_MAX);
        }
        *n -= 1;
        return true;
    }
    return false;
}

void reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(*reg));
}

void reg_reset(Registry *reg)
{
    for (int i = 0; i < reg->n_nodes; i += 1) {
        free(reg->nodes[i].out);
        free(reg->nodes[i].in);
        reg->nodes[i].out = NULL;
        reg->nodes[i].in = NULL;
        reg->nodes[i].out_n = 0;
        reg->nodes[i].out_cap = 0;
        reg->nodes[i].in_n = 0;
        reg->nodes[i].in_cap = 0;
    }
    reg->n_nodes = 0;
    reg->n_edges = 0;
}

void reg_free(Registry *reg)
{
    reg_reset(reg);
    free(reg->nodes);
    free(reg->edges);
    memset(reg, 0, sizeof(*reg));
}

int reg_node_count(const Registry *reg)
{
    return reg->n_nodes;
}

int reg_edge_count(const Registry *reg)
{
    return reg->n_edges;
}

Node *reg_find(Registry *reg, const char *name)
{
    for (int i = 0; i < reg->n_nodes; i += 1) {
        if (strcmp(reg->nodes[i].name, name) == 0) {
            return &reg->nodes[i];
        }
    }
    return NULL;
}

bool reg_has(const Registry *reg, const char *name)
{
    for (int i = 0; i < reg->n_nodes; i += 1) {
        if (strcmp(reg->nodes[i].name, name) == 0) {
            return true;
        }
    }
    return false;
}

Node *reg_add_node(Registry *reg, const char *name, int64_t loc)
{
    if (reg_has(reg, name) || reg->n_nodes >= MAX_MODULES) {
        return NULL;
    }
    if (reg->n_nodes >= reg->cap_nodes) {
        int grown = reg->cap_nodes == 0 ? 8 : reg->cap_nodes * 2;
        Node *fresh = (Node *)realloc(reg->nodes, (size_t)grown * sizeof(Node));
        if (fresh == NULL) {
            return NULL;
        }
        reg->nodes = fresh;
        reg->cap_nodes = grown;
    }
    Node *node = &reg->nodes[reg->n_nodes];
    memset(node, 0, sizeof(*node));
    snprintf(node->name, MOD_NAME_MAX, "%s", name);
    node->loc = loc;
    reg->n_nodes += 1;
    return node;
}

int reg_drop_node(Registry *reg, const char *name)
{
    int index = -1;
    for (int i = 0; i < reg->n_nodes; i += 1) {
        if (strcmp(reg->nodes[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        return -1;
    }
    Node *node = &reg->nodes[index];
    int lost = node->out_n + node->in_n;
    for (int i = 0; i < node->out_n; i += 1) {
        Node *other = reg_find(reg, node->out[i]);
        if (other != NULL) {
            adj_remove(other->in, &other->in_n, name);
        }
    }
    for (int i = 0; i < node->in_n; i += 1) {
        Node *other = reg_find(reg, node->in[i]);
        if (other != NULL) {
            adj_remove(other->out, &other->out_n, name);
        }
    }
    int write = 0;
    for (int i = 0; i < reg->n_edges; i += 1) {
        Edge edge = reg->edges[i];
        if (strcmp(edge.src, name) == 0 || strcmp(edge.dst, name) == 0) {
            continue;
        }
        reg->edges[write] = edge;
        write += 1;
    }
    reg->n_edges = write;
    free(node->out);
    free(node->in);
    reg->nodes[index] = reg->nodes[reg->n_nodes - 1];
    reg->n_nodes -= 1;
    return lost;
}

bool reg_add_edge(Registry *reg, const char *src, const char *dst)
{
    Node *s = reg_find(reg, src);
    Node *d = reg_find(reg, dst);
    if (s == NULL || d == NULL || !dom_edge_allowed(src, dst)) {
        return false;
    }
    if (reg_has_edge(reg, src, dst) || reg->n_edges >= MAX_EDGES) {
        return false;
    }
    if (reg->n_edges >= reg->cap_edges) {
        int grown = reg->cap_edges == 0 ? 8 : reg->cap_edges * 2;
        Edge *fresh = (Edge *)realloc(reg->edges, (size_t)grown * sizeof(Edge));
        if (fresh == NULL) {
            return false;
        }
        reg->edges = fresh;
        reg->cap_edges = grown;
    }
    snprintf(reg->edges[reg->n_edges].src, MOD_NAME_MAX, "%s", src);
    snprintf(reg->edges[reg->n_edges].dst, MOD_NAME_MAX, "%s", dst);
    reg->n_edges += 1;
    adj_push(&s->out, &s->out_n, &s->out_cap, dst);
    adj_push(&d->in, &d->in_n, &d->in_cap, src);
    return true;
}

bool reg_drop_edge(Registry *reg, const char *src, const char *dst)
{
    int at = -1;
    for (int i = 0; i < reg->n_edges; i += 1) {
        if (strcmp(reg->edges[i].src, src) == 0 && strcmp(reg->edges[i].dst, dst) == 0) {
            at = i;
            break;
        }
    }
    if (at < 0) {
        return false;
    }
    for (int i = at; i + 1 < reg->n_edges; i += 1) {
        reg->edges[i] = reg->edges[i + 1];
    }
    reg->n_edges -= 1;
    Node *s = reg_find(reg, src);
    Node *d = reg_find(reg, dst);
    if (s != NULL) {
        adj_remove(s->out, &s->out_n, dst);
    }
    if (d != NULL) {
        adj_remove(d->in, &d->in_n, src);
    }
    return true;
}

bool reg_has_edge(const Registry *reg, const char *src, const char *dst)
{
    for (int i = 0; i < reg->n_edges; i += 1) {
        if (strcmp(reg->edges[i].src, src) == 0 && strcmp(reg->edges[i].dst, dst) == 0) {
            return true;
        }
    }
    return false;
}

static int cmp_name(const void *left, const void *right)
{
    const char *const *a = (const char *const *)left;
    const char *const *b = (const char *const *)right;
    return strcmp(*a, *b);
}

static int cmp_edge(const void *left, const void *right)
{
    const Edge *const *a = (const Edge *const *)left;
    const Edge *const *b = (const Edge *const *)right;
    int primary = strcmp((*a)->src, (*b)->src);
    if (primary != 0) {
        return primary;
    }
    return strcmp((*a)->dst, (*b)->dst);
}

void reg_sorted_names(Registry *reg, const char **out, int *n)
{
    for (int i = 0; i < reg->n_nodes; i += 1) {
        out[i] = reg->nodes[i].name;
    }
    *n = reg->n_nodes;
    qsort((void *)out, (size_t)*n, sizeof(const char *), cmp_name);
}

void reg_sorted_edges(Registry *reg, const Edge **out, int *n)
{
    for (int i = 0; i < reg->n_edges; i += 1) {
        out[i] = &reg->edges[i];
    }
    *n = reg->n_edges;
    qsort((void *)out, (size_t)*n, sizeof(const Edge *), cmp_edge);
}

int reg_roots_count(const Registry *reg)
{
    int total = 0;
    for (int i = 0; i < reg->n_nodes; i += 1) {
        if (reg->nodes[i].in_n == 0) {
            total += 1;
        }
    }
    return total;
}

int reg_leaves_count(const Registry *reg)
{
    int total = 0;
    for (int i = 0; i < reg->n_nodes; i += 1) {
        if (reg->nodes[i].out_n == 0) {
            total += 1;
        }
    }
    return total;
}
