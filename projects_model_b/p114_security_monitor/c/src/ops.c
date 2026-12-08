#include "common.h"

static void ops_alert(const Node *node) {
    const char *level = dom_severity(node->risk, node->state);
    if (strcmp(level, "NONE") != 0) {
        printf("ALERT id=%s level=%s risk=%lld\n", node->id, level,
               (long long)node->risk);
    }
}

StatusCode ops_register(Registry *registry, Journal *journal, const PairList *pairs) {
    const char *allowed[] = {"id", "ip", "zone", "kind", "risk"};
    StatusCode check = lex_require(pairs, allowed, 5, allowed, 5);
    if (check != ST_OK) {
        return check;
    }
    Node node;
    if (dom_build_node(pairs, &node) == NULL) {
        return ST_BAD_VALUE;
    }
    if (reg_get(registry, node.id) != NULL) {
        return ST_EXISTS;
    }
    StatusCode status = reg_add(registry, &node);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_commit(journal, registry);
    if (status != ST_OK) {
        return status;
    }
    printf("OK registered id=%s rev=%lld\n", node.id, (long long)journal->version);
    ops_alert(&node);
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, const PairList *pairs) {
    const char *allowed[] = {"id", "risk", "state"};
    const char *required[] = {"id"};
    StatusCode status = lex_require(pairs, allowed, 3, required, 1);
    if (status != ST_OK || pairs->count == 1) {
        return ST_BAD_ARG;
    }
    Node *node = reg_get(registry, lex_find(pairs, "id"));
    if (node == NULL) {
        return ST_NOT_FOUND;
    }
    Node updated = *node;
    const char *raw_risk = lex_find(pairs, "risk");
    const char *raw_state = lex_find(pairs, "state");
    int64_t risk = updated.risk;
    if (raw_risk != NULL && lex_int(raw_risk, &risk, 0, 1000) != ST_OK) {
        return ST_BAD_VALUE;
    }
    if (raw_state != NULL && dom_parse_state(raw_state, updated.state) != ST_OK) {
        return ST_BAD_VALUE;
    }
    updated.risk = risk;
    *node = updated;
    status = jrn_commit(journal, registry);
    if (status != ST_OK) {
        return status;
    }
    printf("OK updated id=%s risk=%lld state=%s rev=%lld\n", node->id,
           (long long)node->risk, node->state, (long long)journal->version);
    ops_alert(node);
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal, const PairList *pairs) {
    const char *allowed[] = {"id"};
    StatusCode status = lex_require(pairs, allowed, 1, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    const char *node_id = lex_find(pairs, "id");
    if (reg_get(registry, node_id) == NULL) {
        return ST_NOT_FOUND;
    }
    char removed[33];
    strcpy(removed, node_id);
    (void)reg_remove(registry, removed);
    status = jrn_commit(journal, registry);
    if (status != ST_OK) {
        return status;
    }
    printf("OK removed id=%s rev=%lld\n", removed, (long long)journal->version);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, const PairList *pairs) {
    const char *allowed[] = {"rev"};
    StatusCode status = lex_require(pairs, allowed, 1, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t target = 0;
    status = lex_int(lex_find(pairs, "rev"), &target, 0, 1000000000LL);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_rollback(journal, target, registry);
    if (status != ST_OK) {
        return status;
    }
    printf("OK rollback rev=%lld nodes=%d\n", (long long)target, reg_count(registry));
    return ST_OK;
}
