#include "common.h"

const char *dom_parse_kind(const char *token, CliError *err) {
    if (strcmp(token, "module") == 0) {
        return "module";
    }
    if (strcmp(token, "class") == 0) {
        return "class";
    }
    lex_fail(err, "KIND", token);
    return NULL;
}

int dom_build_node(const char *ident, const char *kind, int complexity,
                   const char deps[][DOM_ID_MAX + 1], int dep_count,
                   DomNode *out, CliError *err) {
    if (dep_count > DOM_MAX_DEPS) {
        lex_fail(err, "ARGS", "deps=too-many");
        return 0;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->ident, sizeof(out->ident), "%s", ident);
    snprintf(out->kind, sizeof(out->kind), "%s", kind);
    out->complexity = complexity;
    out->dep_count = dep_count;
    for (int index = 0; index < dep_count; index++) {
        if (strcmp(deps[index], ident) == 0) {
            lex_fail(err, "SELF_DEP", ident);
            return 0;
        }
        for (int prior = 0; prior < index; prior++) {
            if (strcmp(deps[prior], deps[index]) == 0) {
                lex_fail(err, "DUP_DEP", ident);
                return 0;
            }
        }
        snprintf(out->deps[index], sizeof(out->deps[index]), "%s",
                 deps[index]);
    }
    return 1;
}

int64_t dom_edge_total(const DomNode *nodes, int count) {
    int64_t total = 0;
    for (int index = 0; index < count; index++) {
        total += (int64_t)nodes[index].dep_count;
    }
    return total;
}

void dom_node_line(const DomNode *node, int impact, char *out, size_t cap) {
    snprintf(out, cap,
             "NODE id=%s kind=%s complexity=%d deps=%d impact=%d",
             node->ident, node->kind, node->complexity, node->dep_count,
             impact);
}
