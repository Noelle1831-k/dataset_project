#include "common.h"

typedef struct {
    Registry reg;
    OpEngine engine;
    Journal journal;
} App;

static void push_err(Out *out, const char *code, const char *cmd)
{
    char line[96];
    snprintf(line, sizeof(line), "ERR %s %s", code, cmd);
    out_push(out, line);
}

static void commit(App *app, Snapshot *snap, Out *out, int before)
{
    if (out->n > before && strncmp(out->items[before], "OK ", 3) == 0) {
        jrn_push(&app->journal, snap);
        return;
    }
    free(snap->names);
    free(snap->locs);
    free(snap->edges);
}

static bool read_name(const TokenList *list, int index, const char **name, Out *out,
                      const char *cmd)
{
    if (lex_expect_arity(list, 3) != ST_OK) {
        push_err(out, "ARGS", cmd);
        return false;
    }
    if (lex_decode_module(list, index, name) != ST_OK) {
        push_err(out, "ARGS", cmd);
        return false;
    }
    return true;
}

static void handle_register(App *app, const TokenList *list, Out *out)
{
    const char *name = NULL;
    int64_t loc = 0;
    if (!read_name(list, 1, &name, out, "REGISTER")) {
        return;
    }
    if (lex_decode_count(list, 2, 0, MAX_LOC, &loc) != ST_OK) {
        push_err(out, "ARGS", "REGISTER");
        return;
    }
    Snapshot snap;
    jrn_capture(&app->journal, &app->reg, "REGISTER", &snap);
    int before = out->n;
    ops_register(&app->engine, name, loc, out);
    commit(app, &snap, out, before);
}

static void handle_depend(App *app, const TokenList *list, Out *out)
{
    const char *src = NULL;
    const char *dst = NULL;
    if (!read_name(list, 1, &src, out, "DEPEND")) {
        return;
    }
    if (lex_decode_module(list, 2, &dst) != ST_OK) {
        push_err(out, "ARGS", "DEPEND");
        return;
    }
    Snapshot snap;
    jrn_capture(&app->journal, &app->reg, "DEPEND", &snap);
    int before = out->n;
    ops_depend(&app->engine, src, dst, out);
    commit(app, &snap, out, before);
}

static void handle_undepend(App *app, const TokenList *list, Out *out)
{
    const char *src = NULL;
    const char *dst = NULL;
    if (!read_name(list, 1, &src, out, "UNDEPEND")) {
        return;
    }
    if (lex_decode_module(list, 2, &dst) != ST_OK) {
        push_err(out, "ARGS", "UNDEPEND");
        return;
    }
    Snapshot snap;
    jrn_capture(&app->journal, &app->reg, "UNDEPEND", &snap);
    int before = out->n;
    ops_undepend(&app->engine, src, dst, out);
    commit(app, &snap, out, before);
}

static void handle_remove(App *app, const TokenList *list, Out *out)
{
    if (lex_expect_arity(list, 2) != ST_OK) {
        push_err(out, "ARGS", "REMOVE");
        return;
    }
    const char *name = NULL;
    if (lex_decode_module(list, 1, &name) != ST_OK) {
        push_err(out, "ARGS", "REMOVE");
        return;
    }
    Snapshot snap;
    jrn_capture(&app->journal, &app->reg, "REMOVE", &snap);
    int before = out->n;
    ops_remove(&app->engine, name, out);
    commit(app, &snap, out, before);
}

static void handle_analyze(App *app, const TokenList *list, Out *out)
{
    if (lex_expect_arity(list, 1) != ST_OK) {
        push_err(out, "ARGS", "ANALYZE");
        return;
    }
    ops_analyze(&app->engine, out);
}

static void handle_impact(App *app, const TokenList *list, Out *out)
{
    if (lex_expect_arity(list, 2) != ST_OK) {
        push_err(out, "ARGS", "IMPACT");
        return;
    }
    const char *name = NULL;
    if (lex_decode_module(list, 1, &name) != ST_OK) {
        push_err(out, "ARGS", "IMPACT");
        return;
    }
    srch_impact_report(&app->reg, name, out);
}

static void handle_inspect(App *app, const TokenList *list, Out *out)
{
    char line[512];
    if (lex_expect_arity(list, 2) != ST_OK) {
        push_err(out, "ARGS", "INSPECT");
        return;
    }
    const char *name = NULL;
    if (lex_decode_module(list, 1, &name) != ST_OK) {
        push_err(out, "ARGS", "INSPECT");
        return;
    }
    Node *node = reg_find(&app->reg, name);
    if (node == NULL) {
        snprintf(line, sizeof(line), "ERR NOENT INSPECT %s", name);
        out_push(out, line);
        return;
    }
    const char *deps[MAX_MODULES];
    int count = node->out_n;
    for (int i = 0; i < count; i += 1) {
        deps[i] = node->out[i];
    }
    for (int i = 0; i < count; i += 1) {
        for (int j = i + 1; j < count; j += 1) {
            if (strcmp(deps[i], deps[j]) > 0) {
                const char *swap = deps[i];
                deps[i] = deps[j];
                deps[j] = swap;
            }
        }
    }
    size_t need = 2;
    for (int i = 0; i < count; i += 1) {
        need += strlen(deps[i]) + 1;
    }
    char *joined = (char *)malloc(need);
    char *report = (char *)malloc(need + 256);
    if (joined == NULL || report == NULL) {
        free(joined);
        free(report);
        push_err(out, "EMPTY", "INSPECT");
        return;
    }
    size_t used = 0;
    for (int i = 0; i < count; i += 1) {
        if (i > 0) {
            joined[used] = ',';
            used += 1;
        }
        size_t part = strlen(deps[i]);
        memcpy(joined + used, deps[i], part);
        used += part;
    }
    joined[used] = '\0';
    snprintf(report, need + 256,
             "OK INSPECT %s loc=%" PRId64 " out=%d in=%d deps=%s",
             name, node->loc, node->out_n, node->in_n, used == 0 ? "-" : joined);
    out_push(out, report);
    free(joined);
    free(report);
}

static void handle_leaderboard(App *app, const TokenList *list, Out *out)
{
    int64_t k = 5;
    if (lex_expect_range(list, 1, 2) != ST_OK) {
        push_err(out, "ARGS", "LEADERBOARD");
        return;
    }
    if (lex_decode_optional(list, 1, 5, 1, MAX_K, &k) != ST_OK) {
        push_err(out, "ARGS", "LEADERBOARD");
        return;
    }
    srch_leaderboard(&app->reg, k, out);
}

static void handle_metrics(App *app, const TokenList *list, Out *out)
{
    if (lex_expect_arity(list, 1) != ST_OK) {
        push_err(out, "ARGS", "METRICS");
        return;
    }
    met_report(&app->reg, out);
}

static void handle_rollback(App *app, const TokenList *list, Out *out)
{
    char line[128];
    int64_t steps = 1;
    if (lex_expect_range(list, 1, 2) != ST_OK) {
        push_err(out, "ARGS", "ROLLBACK");
        return;
    }
    if (lex_decode_optional(list, 1, 1, 1, MAX_STEPS, &steps) != ST_OK) {
        push_err(out, "ARGS", "ROLLBACK");
        return;
    }
    if (jrn_depth(&app->journal) == 0) {
        out_push(out, "ERR EMPTY ROLLBACK");
        return;
    }
    int64_t done = jrn_rollback(&app->journal, &app->reg, steps);
    snprintf(line, sizeof(line), "OK ROLLBACK %" PRId64 " %d %d", done,
             reg_node_count(&app->reg), reg_edge_count(&app->reg));
    out_push(out, line);
}

static void dispatch(App *app, TokenList *list, Out *out)
{
    const char *cmd = list->cmd;
    if (strcmp(cmd, "REGISTER") == 0) {
        handle_register(app, list, out);
    } else if (strcmp(cmd, "DEPEND") == 0) {
        handle_depend(app, list, out);
    } else if (strcmp(cmd, "UNDEPEND") == 0) {
        handle_undepend(app, list, out);
    } else if (strcmp(cmd, "REMOVE") == 0) {
        handle_remove(app, list, out);
    } else if (strcmp(cmd, "ANALYZE") == 0) {
        handle_analyze(app, list, out);
    } else if (strcmp(cmd, "IMPACT") == 0) {
        handle_impact(app, list, out);
    } else if (strcmp(cmd, "INSPECT") == 0) {
        handle_inspect(app, list, out);
    } else if (strcmp(cmd, "LEADERBOARD") == 0) {
        handle_leaderboard(app, list, out);
    } else if (strcmp(cmd, "METRICS") == 0) {
        handle_metrics(app, list, out);
    } else if (strcmp(cmd, "ROLLBACK") == 0) {
        handle_rollback(app, list, out);
    } else {
        push_err(out, "UNKNOWN", cmd);
    }
}

int main(void)
{
    App app;
    reg_init(&app.reg);
    ops_init(&app.engine, &app.reg);
    jrn_init(&app.journal);
    char line[TOKEN_BUF];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[len - 1] = '\0';
            len -= 1;
        }
        TokenList list;
        Out out;
        out_init(&out);
        if (lex_split(line, &list) != ST_OK) {
            push_err(&out, "ARGS", "-");
        } else if (list.n > 0) {
            if (lex_canonical(&list) != ST_OK) {
                push_err(&out, "UNKNOWN", "-");
            } else if (strcmp(list.cmd, "EXIT") == 0 || strcmp(list.cmd, "QUIT") == 0) {
                out_free(&out);
                break;
            } else {
                dispatch(&app, &list, &out);
            }
        }
        for (int i = 0; i < out.n; i += 1) {
            printf("%s\n", out.items[i]);
        }
        out_free(&out);
    }
    jrn_free(&app.journal);
    reg_free(&app.reg);
    return 0;
}
