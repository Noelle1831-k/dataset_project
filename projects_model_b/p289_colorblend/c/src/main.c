#include "common.h"

static const char *route(OperationEngine *engine, char *tokens[], int count,
                         char *out, size_t cap) {
    char **args = tokens + 1;
    int nargs = count - 1;
    const char *error;
    if (lex_ieq(tokens[0], "CREATE")) {
        return ops_create(engine, args, nargs, out, cap);
    }
    if (lex_ieq(tokens[0], "UPDATE")) {
        return ops_update(engine, args, nargs, out, cap);
    }
    if (lex_ieq(tokens[0], "REMOVE")) {
        return ops_remove(engine, args, nargs, out, cap);
    }
    if (lex_ieq(tokens[0], "ROLLBACK")) {
        return ops_rollback(engine, args, nargs, out, cap);
    }
    if (lex_ieq(tokens[0], "FILTER")) {
        Entity chosen[MAX_ENTITIES];
        char ids[OUT_CAP];
        int chosen_count = 0;
        error = srch_filter(engine->registry, args, nargs, chosen,
                            MAX_ENTITIES, &chosen_count);
        if (error != NULL) return error;
        srch_ids(chosen, chosen_count, ids, sizeof(ids));
        snprintf(out, cap, "FILTER count=%d ids=%s", chosen_count, ids);
        return NULL;
    }
    if (lex_ieq(tokens[0], "LEADERBOARD")) {
        Entity top[MAX_ENTITIES];
        char ids[OUT_CAP];
        int top_count = 0;
        int64_t amount;
        if (nargs != 1) return "BAD_ARITY";
        error = lex_int(args[0], 0, 1000, &amount);
        if (error != NULL) return error;
        error = srch_leaderboard(engine->registry, amount, top,
                                 MAX_ENTITIES, &top_count);
        if (error != NULL) return error;
        srch_ids(top, top_count, ids, sizeof(ids));
        snprintf(out, cap, "LEADERBOARD count=%d ids=%s", top_count, ids);
        return NULL;
    }
    if (lex_ieq(tokens[0], "REPORT")) {
        if (nargs == 0) {
            int64_t values[MAX_ENTITIES];
            int index;
            MetricBundle bundle;
            for (index = 0; index < engine->registry->count; index++) {
                values[index] = engine->registry->items[index].opacity;
            }
            met_evaluate(values, engine->registry->count, &bundle);
            met_render_aggregate(&bundle, out, cap);
            return NULL;
        }
        if (nargs != 1) return "BAD_ARITY";
        {
            const Entity *entity = reg_get(engine->registry, args[0]);
            if (entity == NULL) return "NOT_FOUND";
            met_render_entity(entity, ops_alert(entity), out, cap);
        }
        return NULL;
    }
    return "UNKNOWN_CMD";
}

int main(void) {
    Registry registry;
    OperationEngine engine;
    char line[4096];
    char out[OUT_CAP];
    reg_init(&registry);
    ops_init(&engine, &registry);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *parts[MAX_TOKENS];
        int count = lex_split(line, parts, MAX_TOKENS);
        const char *error;
        if (count < 0 || count == 0) {
            if (count < 0) {
                puts("ERR BAD_ARITY");
            }
            continue;
        }
        if (lex_ieq(parts[0], "EXIT") || lex_ieq(parts[0], "QUIT")) {
            break;
        }
        error = route(&engine, parts, count, out, sizeof(out));
        if (error != NULL) {
            printf("ERR %s\n", error);
        } else {
            printf("%s\n", out);
        }
    }
    return 0;
}
