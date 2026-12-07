#include "common.h"

static const char *INIT_ALLOWED[] = {"gold", "mana", "wood", "pop", "happy"};
static const char *BUILD_ALLOWED[] = {"id", "type", "x", "y", "tier"};
static const char *ID_ALLOWED[] = {"id"};
static const char *STEP_ALLOWED[] = {"n"};
static const char *SUMMARY_ALLOWED[] = {"mode"};
static const char *INSPECT_ALLOWED[] = {"mode", "id"};
static const char *LIST_ALLOWED[] = {"mode", "type", "tier", "sort", "order", "limit"};
static const char *BOARD_ALLOWED[] = {"mode", "limit"};
static const char *STATS_ALLOWED[] = {"mode"};

static bool known_command(const char *command) {
    return strcmp(command, "INIT") == 0 || strcmp(command, "BUILD") == 0 ||
           strcmp(command, "UPGRADE") == 0 || strcmp(command, "DEMOLISH") == 0 ||
           strcmp(command, "STEP") == 0 || strcmp(command, "UNDO") == 0 ||
           strcmp(command, "REPORT") == 0;
}

static bool optional_int(const Pairs *pairs, const char *name, i64 fallback, i64 low,
                         i64 high, i64 *value) {
    const char *text = pairs_get(pairs, name);
    if (text == NULL) {
        *value = fallback;
        return true;
    }
    return lex_int(text, value) && *value >= low && *value <= high;
}

static void route_report(const Pairs *pairs, Engine *engine, Out *out) {
    char mode[16] = "summary";
    const char *mode_text = pairs_get(pairs, "mode");
    if (mode_text != NULL) {
        lex_lower(mode_text, mode, sizeof(mode));
    }
    const char *const *allowed = SUMMARY_ALLOWED;
    int allowed_count = 1;
    if (strcmp(mode, "summary") == 0) {
        allowed = SUMMARY_ALLOWED;
        allowed_count = 1;
    } else if (strcmp(mode, "inspect") == 0) {
        allowed = INSPECT_ALLOWED;
        allowed_count = 2;
    } else if (strcmp(mode, "list") == 0) {
        allowed = LIST_ALLOWED;
        allowed_count = 6;
    } else if (strcmp(mode, "leaderboard") == 0) {
        allowed = BOARD_ALLOWED;
        allowed_count = 2;
    } else if (strcmp(mode, "stats") == 0) {
        allowed = STATS_ALLOWED;
        allowed_count = 1;
    } else {
        out_add(out, "ERR BAD_MODE mode=%s\n", mode);
        return;
    }
    if (!lex_extra(pairs, allowed, allowed_count, out)) {
        return;
    }
    if (strcmp(mode, "summary") == 0) {
        met_summary(engine, out);
        return;
    }
    if (strcmp(mode, "stats") == 0) {
        met_statistics(&engine->registry, out);
        return;
    }
    if (strcmp(mode, "inspect") == 0) {
        const char *id_text = pairs_get(pairs, "id");
        char id[TOWN_ID_SIZE];
        if (id_text == NULL) {
            out_add(out, "ERR ARG_MISSING key=id\n");
            return;
        }
        if (!lex_id(id_text, id, sizeof(id))) {
            out_add(out, "ERR BAD_VALUE\n");
            return;
        }
        Building *item = reg_find(&engine->registry, id);
        if (item == NULL) {
            out_add(out, "ERR NOT_FOUND id=%s\n", id);
            return;
        }
        met_inspect(item, out);
        return;
    }
    i64 limit = 0;
    i64 fallback = strcmp(mode, "leaderboard") == 0 ? 5 : 50;
    if (!optional_int(pairs, "limit", fallback, 1, 100, &limit)) {
        out_add(out, "ERR BAD_VALUE\n");
        return;
    }
    Building rows[TOWN_MAX_BUILDINGS];
    if (strcmp(mode, "leaderboard") == 0) {
        int count = srch_leaderboard(&engine->registry, limit, rows);
        for (int index = 0; index < count; index++) {
            met_rank_row(index + 1, &rows[index], out);
        }
        out_add(out, "COUNT n=%d\n", count);
        return;
    }
    char type[TOWN_TYPE_SIZE] = "all";
    const char *type_text = pairs_get(pairs, "type");
    if (type_text != NULL) {
        char lower[TOWN_TYPE_SIZE];
        lex_lower(type_text, lower, sizeof(lower));
        if (strcmp(lower, "all") != 0 && !lex_type(type_text, type, sizeof(type))) {
            out_add(out, "ERR BAD_VALUE\n");
            return;
        }
    }
    i64 tier = 0;
    if (!optional_int(pairs, "tier", 0, 0, TOWN_MAX_TIER, &tier)) {
        out_add(out, "ERR BAD_VALUE\n");
        return;
    }
    char sort_key[16] = "value";
    char order[16] = "desc";
    const char *sort_text = pairs_get(pairs, "sort");
    const char *order_text = pairs_get(pairs, "order");
    if (sort_text != NULL) {
        lex_lower(sort_text, sort_key, sizeof(sort_key));
    }
    if (order_text != NULL) {
        lex_lower(order_text, order, sizeof(order));
    }
    if (strcmp(sort_key, "id") != 0 && strcmp(sort_key, "tier") != 0 &&
        strcmp(sort_key, "value") != 0) {
        out_add(out, "ERR BAD_VALUE\n");
        return;
    }
    if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) {
        out_add(out, "ERR BAD_VALUE\n");
        return;
    }
    int count = srch_filtered(&engine->registry, type, tier, rows);
    srch_order(rows, count, sort_key, strcmp(order, "desc") == 0);
    if (limit < count) {
        count = (int)limit;
    }
    for (int index = 0; index < count; index++) {
        met_list_row(index + 1, &rows[index], out);
    }
    out_add(out, "COUNT n=%d\n", count);
}

static void dispatch(const char *command, const Pairs *pairs, Engine *engine, Out *out) {
    const char *const *allowed = NULL;
    int allowed_count = 0;
    if (strcmp(command, "INIT") == 0) {
        allowed = INIT_ALLOWED;
        allowed_count = 5;
    } else if (strcmp(command, "BUILD") == 0) {
        allowed = BUILD_ALLOWED;
        allowed_count = 5;
    } else if (strcmp(command, "UPGRADE") == 0 ||
               strcmp(command, "DEMOLISH") == 0) {
        allowed = ID_ALLOWED;
        allowed_count = 1;
    } else if (strcmp(command, "STEP") == 0 || strcmp(command, "UNDO") == 0) {
        allowed = STEP_ALLOWED;
        allowed_count = 1;
    }
    if (allowed != NULL && !lex_extra(pairs, allowed, allowed_count, out)) {
        return;
    }
    if (strcmp(command, "INIT") == 0) {
        ops_reset(engine, pairs, out);
    } else if (strcmp(command, "BUILD") == 0) {
        ops_build(engine, pairs, out);
    } else if (strcmp(command, "UPGRADE") == 0) {
        ops_upgrade(engine, pairs, out);
    } else if (strcmp(command, "DEMOLISH") == 0) {
        ops_demolish(engine, pairs, out);
    } else if (strcmp(command, "STEP") == 0) {
        ops_step(engine, pairs, out);
    } else if (strcmp(command, "UNDO") == 0) {
        ops_undo(engine, pairs, out);
    } else {
        route_report(pairs, engine, out);
    }
}

int main(void) {
    Engine engine;
    memset(&engine, 0, sizeof(engine));
    engine.state = (TownState){0, 1200, 900, 800, 20, 5000};
    char raw[2048];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        if (strchr(raw, '\n') == NULL && !feof(stdin)) {
            int extra = 0;
            while ((extra = fgetc(stdin)) != '\n' && extra != EOF) {
                /* discard the oversized tail without changing protocol state */
            }
        }
        Line line;
        if (!lex_split(raw, &line)) {
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0 ||
            strcmp(line.command, "QUIT") == 0) {
            return 0;
        }
        Pairs pairs;
        Out out;
        out_init(&out);
        if (!lex_pairs(&line, &pairs)) {
            out_add(&out, "ERR SYNTAX\n");
        } else if (!known_command(line.command)) {
            out_add(&out, "ERR UNKNOWN_CMD\n");
        } else if (!engine.ready && strcmp(line.command, "INIT") != 0) {
            out_add(&out, "ERR NOT_INITIALIZED\n");
        } else {
            dispatch(line.command, &pairs, &engine, &out);
        }
        fputs(out.text, stdout);
    }
    return 0;
}
