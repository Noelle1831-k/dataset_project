#include "common.h"

static const char *REGISTER_USAGE = "REGISTER id kind complexity [deps=...]";
static const char *UPDATE_USAGE = "UPDATE id [kind=...] [complexity=...] [deps=...]";
static const char *REMOVE_USAGE = "REMOVE id";
static const char *ROLLBACK_USAGE = "ROLLBACK n";

static void ops_state(char *out, size_t cap, const char *verb,
                      const DomNode *node, const Registry *reg) {
    snprintf(out, cap,
             "OK %s id=%s kind=%s complexity=%d deps=%d nodes=%d edges=%" PRId64,
             verb, node->ident, node->kind, node->complexity, node->dep_count,
             reg->count, reg_edges(reg));
}

static int ops_check_deps(const Registry *reg, const char deps[][DOM_ID_MAX + 1],
                          int dep_count, CliError *err) {
    for (int index = 0; index < dep_count; index++) {
        if (!reg_exists(reg, deps[index])) {
            lex_fail(err, "DEP_NOT_FOUND", deps[index]);
            return 0;
        }
    }
    return 1;
}

int ops_register(Registry *reg, Journal *journal, const TokenVec *tokens,
                 CliError *err) {
    int arg_count = tokens->count - 1;
    if (arg_count != 3 && arg_count != 4) {
        lex_fail(err, "ARGS", REGISTER_USAGE);
        return 0;
    }
    char ident[DOM_ID_MAX + 1];
    char kind[8];
    int complexity = 0;
    if (!lex_parse_ident(tokens->items[1], ident, err) ||
        !lex_parse_unsigned(tokens->items[3], 0, 1000, "complexity",
                            &complexity, err)) {
        return 0;
    }
    const char *parsed_kind = dom_parse_kind(tokens->items[2], err);
    if (parsed_kind == NULL) {
        return 0;
    }
    snprintf(kind, sizeof(kind), "%s", parsed_kind);
    char deps[DOM_MAX_DEPS][DOM_ID_MAX + 1];
    int dep_count = 0;
    if (arg_count == 4) {
        LexOptions options;
        const char *allowed[] = {"deps"};
        if (!lex_parse_options(tokens, 4, allowed, 1, &options, err)) {
            return 0;
        }
        const char *value = lex_option_value(&options, "deps");
        if (!lex_parse_deps(value, deps, &dep_count, err)) {
            return 0;
        }
    }
    if (reg_exists(reg, ident)) {
        lex_fail(err, "DUPLICATE", ident);
        return 0;
    }
    if (!ops_check_deps(reg, deps, dep_count, err)) {
        return 0;
    }
    DomNode node;
    if (!dom_build_node(ident, kind, complexity, deps, dep_count, &node, err)) {
        return 0;
    }
    if (!jrn_record(journal, reg, err) || !reg_add(reg, &node, err)) {
        return 0;
    }
    char line[256];
    ops_state(line, sizeof(line), "REGISTER", &node, reg);
    printf("%s\n", line);
    return 1;
}

int ops_update(Registry *reg, Journal *journal, const TokenVec *tokens,
               CliError *err) {
    int arg_count = tokens->count - 1;
    if (arg_count < 2 || arg_count > 4) {
        lex_fail(err, "ARGS", UPDATE_USAGE);
        return 0;
    }
    char ident[DOM_ID_MAX + 1];
    if (!lex_parse_ident(tokens->items[1], ident, err)) {
        return 0;
    }
    LexOptions options;
    const char *allowed[] = {"kind", "complexity", "deps"};
    if (!lex_parse_options(tokens, 2, allowed, 3, &options, err)) {
        return 0;
    }
    if (options.count == 0) {
        lex_fail(err, "ARGS", UPDATE_USAGE);
        return 0;
    }
    int index = reg_find(reg, ident);
    if (index < 0) {
        lex_fail(err, "NOT_FOUND", ident);
        return 0;
    }
    DomNode old = reg->nodes[index];
    char kind[8];
    snprintf(kind, sizeof(kind), "%s", old.kind);
    const char *kind_value = lex_option_value(&options, "kind");
    if (kind_value != NULL) {
        const char *parsed_kind = dom_parse_kind(kind_value, err);
        if (parsed_kind == NULL) {
            return 0;
        }
        snprintf(kind, sizeof(kind), "%s", parsed_kind);
    }
    int complexity = old.complexity;
    const char *complexity_value = lex_option_value(&options, "complexity");
    if (complexity_value != NULL &&
        !lex_parse_unsigned(complexity_value, 0, 1000, "complexity",
                            &complexity, err)) {
        return 0;
    }
    char deps[DOM_MAX_DEPS][DOM_ID_MAX + 1];
    int dep_count = old.dep_count;
    for (int dep = 0; dep < old.dep_count; dep++) {
        snprintf(deps[dep], sizeof(deps[dep]), "%s", old.deps[dep]);
    }
    const char *deps_value = lex_option_value(&options, "deps");
    if (deps_value != NULL && !lex_parse_deps(deps_value, deps, &dep_count, err)) {
        return 0;
    }
    if (!ops_check_deps(reg, deps, dep_count, err)) {
        return 0;
    }
    DomNode node;
    if (!dom_build_node(ident, kind, complexity, deps, dep_count, &node, err)) {
        return 0;
    }
    if (!jrn_record(journal, reg, err) || !reg_replace(reg, &node, err)) {
        return 0;
    }
    char line[256];
    ops_state(line, sizeof(line), "UPDATE", &node, reg);
    printf("%s\n", line);
    return 1;
}

int ops_remove(Registry *reg, Journal *journal, const TokenVec *tokens,
               CliError *err) {
    int arg_count = tokens->count - 1;
    if (arg_count != 1) {
        lex_fail(err, "ARGS", REMOVE_USAGE);
        return 0;
    }
    char ident[DOM_ID_MAX + 1];
    if (!lex_parse_ident(tokens->items[1], ident, err)) {
        return 0;
    }
    if (!reg_exists(reg, ident)) {
        lex_fail(err, "NOT_FOUND", ident);
        return 0;
    }
    int dependents = reg_direct_count(reg, ident);
    if (dependents > 0) {
        char detail[LEX_DETAIL_CAP];
        snprintf(detail, sizeof(detail), "%s dependents=%d", ident, dependents);
        lex_fail(err, "IN_USE", detail);
        return 0;
    }
    if (!jrn_record(journal, reg, err) || !reg_remove(reg, ident, err)) {
        return 0;
    }
    printf("OK REMOVE id=%s nodes=%d edges=%" PRId64 "\n",
           ident, reg->count, reg_edges(reg));
    return 1;
}

int ops_rollback(Registry *reg, Journal *journal, const TokenVec *tokens,
                 CliError *err) {
    int arg_count = tokens->count - 1;
    if (arg_count != 1) {
        lex_fail(err, "ARGS", ROLLBACK_USAGE);
        return 0;
    }
    int steps = 0;
    if (!lex_parse_unsigned(tokens->items[1], 1, 100, "steps", &steps, err)) {
        return 0;
    }
    if (!jrn_rollback(journal, reg, steps, err)) {
        return 0;
    }
    printf("OK ROLLBACK restored=%d nodes=%d edges=%" PRId64 " history=%d\n",
           steps, reg->count, reg_edges(reg), jrn_size(journal));
    return 1;
}
