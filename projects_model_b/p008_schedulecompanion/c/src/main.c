#include "common.h"

static int is_known(const char *cmd) {
    return strcmp(cmd, "ADD") == 0 || strcmp(cmd, "UPDATE") == 0
        || strcmp(cmd, "REMOVE") == 0 || strcmp(cmd, "PLAN") == 0
        || strcmp(cmd, "FILTER") == 0 || strcmp(cmd, "REPORT") == 0
        || strcmp(cmd, "ROLLBACK") == 0;
}

static int allowed_keys(const char *cmd, const char *const **keys) {
    static const char *const add[] = {"id", "pri", "dur", "due", "tag"};
    static const char *const remove[] = {"id"};
    static const char *const plan[] = {"budget"};
    static const char *const filter[] = {"pri_min", "due_max", "tag"};
    static const char *const rollback[] = {"steps"};
    if (strcmp(cmd, "ADD") == 0 || strcmp(cmd, "UPDATE") == 0) {
        *keys = add;
        return 5;
    }
    if (strcmp(cmd, "REMOVE") == 0) {
        *keys = remove;
        return 1;
    }
    if (strcmp(cmd, "PLAN") == 0) {
        *keys = plan;
        return 1;
    }
    if (strcmp(cmd, "FILTER") == 0) {
        *keys = filter;
        return 3;
    }
    if (strcmp(cmd, "ROLLBACK") == 0) {
        *keys = rollback;
        return 1;
    }
    *keys = NULL;
    return 0;
}

static void flush_lines(const LineBuf *lines) {
    for (int i = 0; i < lines->count; ++i) {
        printf("%s\n", lines->items[i]);
    }
}

static void handle_report(const OperationEngine *engine) {
    Task *tasks = reg_all(&engine->registry);
    LineBuf lines;
    lb_init(&lines);
    met_report(tasks, reg_size(&engine->registry), &lines);
    flush_lines(&lines);
    lb_free(&lines);
    free(tasks);
}

static void handle_filter(const OperationEngine *engine, const PairSet *args) {
    FilterSpec spec;
    char error[96];
    if (!srch_decode_filter(args, &spec, error, sizeof(error))) {
        printf("%s\n", met_render_error("BAD_ARG", error));
        return;
    }
    Task *tasks = reg_all(&engine->registry);
    int count = reg_size(&engine->registry);
    int hit_count = 0;
    Task *hits = srch_filter(tasks, count, &spec, &hit_count);
    LineBuf lines;
    lb_init(&lines);
    srch_render_filter(hits, hit_count, &lines);
    flush_lines(&lines);
    lb_free(&lines);
    free(hits);
    free(tasks);
}

int main(void) {
    OperationEngine engine;
    reg_init(&engine.registry);
    jrn_init(&engine.journal);
    engine.revision = 1;
    engine.alerts = 0;
    char raw[4096];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        TokenList tokens;
        if (lex_split(raw, &tokens) < 0 || tokens.count == 0) {
            continue;
        }
        char cmd[32];
        lex_command(&tokens, cmd, sizeof(cmd));
        if (strcmp(cmd, "EXIT") == 0 || strcmp(cmd, "QUIT") == 0) {
            break;
        }
        if (!is_known(cmd)) {
            printf("%s\n", met_render_error("UNKNOWN", cmd));
            continue;
        }
        if (strcmp(cmd, "REPORT") == 0) {
            if (tokens.count != 1) {
                printf("%s\n", met_render_error("BAD_ARG", "argc REPORT"));
                continue;
            }
            handle_report(&engine);
            continue;
        }
        const char *const *allowed = NULL;
        int allowed_n = allowed_keys(cmd, &allowed);
        PairSet args;
        (void)lex_parse_pairs(&tokens, allowed, allowed_n, &args);
        if (!args.ok) {
            printf("%s\n", met_render_error("BAD_ARG", args.error));
            continue;
        }
        if (strcmp(cmd, "FILTER") == 0) {
            handle_filter(&engine, &args);
            continue;
        }
        Outcome result;
        if (strcmp(cmd, "ADD") == 0) {
            result = ops_add(&engine, &args);
        } else if (strcmp(cmd, "UPDATE") == 0) {
            result = ops_update(&engine, &args);
        } else if (strcmp(cmd, "REMOVE") == 0) {
            result = ops_remove(&engine, &args);
        } else if (strcmp(cmd, "PLAN") == 0) {
            result = ops_plan(&engine, &args);
        } else {
            result = ops_rollback(&engine, &args);
        }
        if (result.ok) {
            flush_lines(&result.lines);
        } else {
            printf("ERR %s\n", result.code);
        }
        lb_free(&result.lines);
    }
    jrn_clear(&engine.journal);
    reg_free(&engine.registry);
    return 0;
}
