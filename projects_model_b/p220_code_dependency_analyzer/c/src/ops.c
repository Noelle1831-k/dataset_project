#include "common.h"

void ops_init(OpEngine *ops, Registry *reg)
{
    ops->reg = reg;
    ops->rejected = 0;
    ops->accepted = 0;
    ops->cycles = 0;
}

bool ops_reachable(const OpEngine *ops, const char *start, const char *goal)
{
    if (strcmp(start, goal) == 0) {
        return true;
    }
    const char *seen[MAX_MODULES];
    int seen_n = 0;
    const char *queue[MAX_MODULES];
    int queue_n = 0;
    seen[seen_n] = start;
    seen_n += 1;
    queue[queue_n] = start;
    queue_n += 1;
    int head = 0;
    while (head < queue_n) {
        const char *cur = queue[head];
        head += 1;
        Node *node = reg_find(ops->reg, cur);
        if (node == NULL) {
            continue;
        }
        for (int i = 0; i < node->out_n; i += 1) {
            const char *next = node->out[i];
            if (strcmp(next, goal) == 0) {
                return true;
            }
            bool known = false;
            for (int k = 0; k < seen_n; k += 1) {
                if (strcmp(seen[k], next) == 0) {
                    known = true;
                    break;
                }
            }
            if (!known && seen_n < MAX_MODULES && queue_n < MAX_MODULES) {
                seen[seen_n] = next;
                seen_n += 1;
                queue[queue_n] = next;
                queue_n += 1;
            }
        }
    }
    return false;
}

void ops_register(OpEngine *ops, const char *name, int64_t loc, Out *out)
{
    char line[128];
    Node *node = reg_add_node(ops->reg, name, loc);
    if (node == NULL) {
        snprintf(line, sizeof(line), "ERR DUP REGISTER %s", name);
        out_push(out, line);
        return;
    }
    snprintf(line, sizeof(line), "OK REGISTERED %s %" PRId64, name, loc);
    out_push(out, line);
}

void ops_depend(OpEngine *ops, const char *src, const char *dst, Out *out)
{
    char line[192];
    if (!reg_has(ops->reg, src) || !reg_has(ops->reg, dst)) {
        snprintf(line, sizeof(line), "ERR NOENT DEPEND %s %s", src, dst);
        out_push(out, line);
        return;
    }
    if (!dom_edge_allowed(src, dst) || reg_has_edge(ops->reg, src, dst)) {
        ops->rejected += 1;
        snprintf(line, sizeof(line), "ERR EDGE DEPEND %s %s", src, dst);
        out_push(out, line);
        return;
    }
    if (ops_reachable(ops, dst, src)) {
        ops->rejected += 1;
        ops->cycles += 1;
        snprintf(line, sizeof(line), "ERR CYCLE DEPEND %s %s", src, dst);
        out_push(out, line);
        return;
    }
    reg_add_edge(ops->reg, src, dst);
    ops->accepted += 1;
    snprintf(line, sizeof(line), "OK DEPEND %s %s %d", src, dst, reg_edge_count(ops->reg));
    out_push(out, line);
}

void ops_undepend(OpEngine *ops, const char *src, const char *dst, Out *out)
{
    char line[192];
    if (!reg_has(ops->reg, src) || !reg_has(ops->reg, dst)) {
        snprintf(line, sizeof(line), "ERR NOENT UNDEPEND %s %s", src, dst);
        out_push(out, line);
        return;
    }
    if (!reg_drop_edge(ops->reg, src, dst)) {
        snprintf(line, sizeof(line), "ERR NOENT UNDEPEND %s %s", src, dst);
        out_push(out, line);
        return;
    }
    snprintf(line, sizeof(line), "OK UNDEPEND %s %s %d", src, dst,
             reg_edge_count(ops->reg));
    out_push(out, line);
}

void ops_remove(OpEngine *ops, const char *name, Out *out)
{
    char line[128];
    if (!reg_has(ops->reg, name)) {
        snprintf(line, sizeof(line), "ERR NOENT REMOVE %s", name);
        out_push(out, line);
        return;
    }
    int lost = reg_drop_node(ops->reg, name);
    snprintf(line, sizeof(line), "OK REMOVE %s %d %d", name, lost,
             reg_node_count(ops->reg));
    out_push(out, line);
}

void ops_analyze(OpEngine *ops, Out *out)
{
    char line[256];
    char pair[96];
    if (reg_node_count(ops->reg) == 0) {
        out_push(out, "ERR EMPTY ANALYZE");
        return;
    }
    snprintf(line, sizeof(line),
             "OK ANALYZE nodes=%d edges=%d cycles=0 roots=%d leaves=%d density=%" PRId64,
             reg_node_count(ops->reg), reg_edge_count(ops->reg),
             reg_roots_count(ops->reg), reg_leaves_count(ops->reg),
             dom_density_bp(reg_node_count(ops->reg), reg_edge_count(ops->reg)));
    out_push(out, line);
    const Edge *sorted[MAX_EDGES];
    int count = 0;
    reg_sorted_edges(ops->reg, sorted, &count);
    for (int i = 0; i < count; i += 1) {
        dom_format_pair(pair, sizeof(pair), sorted[i]->src, sorted[i]->dst);
        snprintf(line, sizeof(line), "EDGE %s", pair);
        out_push(out, line);
    }
}
