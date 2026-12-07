#include "common.h"

static int compare_road_id(const void *left, const void *right) {
    const Road *a = (const Road *)left;
    const Road *b = (const Road *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *reg) {
    reg->count = 0;
}

Road *reg_find(Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->count; ++i) {
        if (strcmp(reg->roads[i].id, id) == 0) {
            return &reg->roads[i];
        }
    }
    return NULL;
}

bool reg_insert(Registry *reg, const Road *road) {
    if (reg->count >= MAX_ROADS || reg_find(reg, road->id) != NULL) {
        return false;
    }
    reg->roads[reg->count++] = *road;
    return true;
}

bool reg_remove(Registry *reg, const char *id, Road *removed) {
    int i;
    for (i = 0; i < reg->count; ++i) {
        if (strcmp(reg->roads[i].id, id) == 0) {
            if (removed != NULL) {
                *removed = reg->roads[i];
            }
            for (; i + 1 < reg->count; ++i) {
                reg->roads[i] = reg->roads[i + 1];
            }
            --reg->count;
            return true;
        }
    }
    return false;
}

bool reg_replace(Registry *reg, const Road *road) {
    Road *current = reg_find(reg, road->id);
    if (current == NULL) {
        return false;
    }
    *current = *road;
    return true;
}

int reg_all(Registry *reg, Road *out, int max) {
    int n = reg->count < max ? reg->count : max;
    int i;
    for (i = 0; i < n; ++i) {
        out[i] = reg->roads[i];
    }
    qsort(out, (size_t)n, sizeof(Road), compare_road_id);
    return n;
}

int reg_outgoing(Registry *reg, const char *node, Road *out, int max) {
    int n = 0;
    int i;
    for (i = 0; i < reg->count && n < max; ++i) {
        if (strcmp(reg->roads[i].src, node) == 0) {
            out[n++] = reg->roads[i];
        }
    }
    qsort(out, (size_t)n, sizeof(Road), compare_road_id);
    return n;
}

int reg_node_count(Registry *reg) {
    char names[MAX_NODES][MAX_NAME_LEN + 1];
    int count = 0;
    int i;
    int j;
    for (i = 0; i < reg->count; ++i) {
        const char *candidates[2] = {reg->roads[i].src, reg->roads[i].dst};
        int k;
        for (k = 0; k < 2; ++k) {
            bool found = false;
            for (j = 0; j < count; ++j) {
                if (strcmp(names[j], candidates[k]) == 0) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                snprintf(names[count], sizeof(names[count]), "%s", candidates[k]);
                ++count;
            }
        }
    }
    return count;
}

int reg_size(Registry *reg) {
    return reg->count;
}
