#include "common.h"

void ops_init(Engine *engine, int64_t budget) {
    reg_init(&engine->reg);
    engine->initialized = true;
    engine->budget = budget;
}

bool ops_ready(const Engine *engine) {
    return engine->initialized;
}

int64_t ops_remaining(const Engine *engine) {
    return engine->budget - reg_total_spent(&engine->reg);
}

StatusCode ops_register_node(Engine *engine, const char *id, int tier,
                             int64_t cost, int max_rank, const char *prereq) {
    if (reg_find(&engine->reg, id) != NULL) {
        return ST_DUP;
    }
    if (prereq[0] != '\0') {
        const Node *parent = reg_find_const(&engine->reg, prereq);
        if (parent == NULL || parent->tier >= tier) {
            return ST_PREREQ;
        }
    }
    Node node;
    memset(&node, 0, sizeof(node));
    snprintf(node.id, ID_MAX, "%s", id);
    snprintf(node.prereq, ID_MAX, "%s", prereq);
    node.tier = tier;
    node.cost = cost;
    node.max_rank = max_rank;
    node.ranks = 0;
    if (!reg_add(&engine->reg, &node)) {
        return ST_STATE;
    }
    return ST_OK;
}

StatusCode ops_learn(Engine *engine, const char *id, int ranks) {
    Node *node = reg_find(&engine->reg, id);
    if (node == NULL) {
        return ST_NOT_FOUND;
    }
    if (node->ranks + ranks > node->max_rank) {
        return ST_RANK;
    }
    const Node *parent = node->prereq[0] == '\0' ? NULL : reg_find_const(&engine->reg, node->prereq);
    if (!dom_prereq_ready(node, parent)) {
        return ST_PREREQ;
    }
    int64_t charge = (int64_t)ranks * node->cost;
    if (charge > ops_remaining(engine)) {
        return ST_BUDGET;
    }
    node->ranks += ranks;
    return ST_OK;
}

StatusCode ops_unlearn(Engine *engine, const char *id, int ranks) {
    Node *node = reg_find(&engine->reg, id);
    if (node == NULL) {
        return ST_NOT_FOUND;
    }
    if (ranks > node->ranks) {
        return ST_RANK;
    }
    for (int i = 0; i < engine->reg.count; i++) {
        const Node *child = &engine->reg.nodes[i];
        if (strcmp(child->prereq, id) == 0 && child->ranks > 0) {
            return ST_DEPENDENT;
        }
    }
    node->ranks -= ranks;
    return ST_OK;
}

const char *ops_node_status(const Engine *engine, const Node *node) {
    const Node *parent = node->prereq[0] == '\0' ? NULL : reg_find_const(&engine->reg, node->prereq);
    return dom_status(node, parent);
}

int64_t ops_missing_ranks(const Engine *engine, const Node *node) {
    const Node *parent = node->prereq[0] == '\0' ? NULL : reg_find_const(&engine->reg, node->prereq);
    return dom_need_ranks(node, parent);
}

void ops_snapshot(const Engine *engine, GameState *state) {
    state->initialized = engine->initialized;
    state->budget = engine->budget;
    state->node_count = engine->reg.count;
    if (state->node_count > 0) {
        memcpy(state->nodes, engine->reg.nodes, sizeof(Node) * (size_t)state->node_count);
    }
}

void ops_restore(Engine *engine, const GameState *state) {
    engine->initialized = state->initialized;
    engine->budget = state->budget;
    reg_load(&engine->reg, state);
}
