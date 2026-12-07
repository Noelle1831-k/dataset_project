#include "common.h"

void ops_init(Engine *engine, Registry *reg, Journal *journal) {
    engine->reg = reg;
    engine->journal = journal;
}

void ops_add(Engine *engine, char **args, int argc, Output *out) {
    int64_t distance;
    int64_t traffic;
    int64_t quality;
    Road road;
    if (argc != 6) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    if (!lex_valid_name(args[0]) || !lex_valid_name(args[1])
            || !lex_valid_name(args[2])) {
        out_error(out, ST_BAD_ID);
        return;
    }
    if (!lex_parse_int(args[3], 1, 100000, &distance)
            || !lex_parse_int(args[4], 0, 100, &traffic)
            || !lex_parse_int(args[5], 0, 100, &quality)) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    if (reg_find(engine->reg, args[0]) != NULL) {
        out_error(out, ST_DUP_ID);
        return;
    }
    road = dom_make(args[0], args[1], args[2], distance, traffic, quality);
    reg_insert(engine->reg, &road);
    jrn_record(engine->journal, JK_ADD, &road);
    out_add(out, "OK ADDED %s", road.id);
}

void ops_update(Engine *engine, char **args, int argc, Output *out) {
    char *keys[MAX_TOKENS];
    char *vals[MAX_TOKENS];
    int field_count = 0;
    int i;
    Road old;
    Road replacement;
    Road *current;
    StatusCode status;
    if (argc < 2) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    if (!lex_valid_name(args[0])) {
        out_error(out, ST_BAD_ID);
        return;
    }
    current = reg_find(engine->reg, args[0]);
    if (current == NULL) {
        out_error(out, ST_NOT_FOUND);
        return;
    }
    status = lex_decode_fields(args + 1, argc - 1, ROAD_FIELDS,
                               ROAD_FIELD_COUNT, keys, vals, &field_count);
    if (status != ST_OK) {
        out_error(out, status);
        return;
    }
    if (field_count == 0) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    old = *current;
    replacement = old;
    for (i = 0; i < field_count; ++i) {
        int64_t low;
        int64_t high;
        int64_t value;
        dom_bounds(keys[i], &low, &high);
        if (!lex_parse_int(vals[i], low, high, &value)) {
            out_error(out, ST_BAD_ARG);
            return;
        }
        dom_set_value(&replacement, keys[i], value);
    }
    reg_replace(engine->reg, &replacement);
    jrn_record(engine->journal, JK_UPDATE, &old);
    out_add(out, "OK UPDATED %s distance=%" PRId64 " traffic=%" PRId64
            " quality=%" PRId64, replacement.id, replacement.distance,
            replacement.traffic, replacement.quality);
}

void ops_remove(Engine *engine, char **args, int argc, Output *out) {
    Road removed;
    if (argc != 1) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    if (!lex_valid_name(args[0])) {
        out_error(out, ST_BAD_ID);
        return;
    }
    if (reg_find(engine->reg, args[0]) == NULL) {
        out_error(out, ST_NOT_FOUND);
        return;
    }
    reg_remove(engine->reg, args[0], &removed);
    jrn_record(engine->journal, JK_REMOVE, &removed);
    out_add(out, "OK REMOVED %s", removed.id);
}

void ops_inspect(Engine *engine, char **args, int argc, Output *out) {
    Road *road;
    if (argc != 1) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    if (!lex_valid_name(args[0])) {
        out_error(out, ST_BAD_ID);
        return;
    }
    road = reg_find(engine->reg, args[0]);
    if (road == NULL) {
        out_error(out, ST_NOT_FOUND);
        return;
    }
    out_add(out, "OK INSPECT %s from=%s to=%s distance=%" PRId64
            " traffic=%" PRId64 " quality=%" PRId64, road->id, road->src,
            road->dst, road->distance, road->traffic, road->quality);
}

void ops_route(Engine *engine, char **args, int argc, Output *out) {
    RouteResult result;
    char path[OUT_LINE_MAX];
    size_t used = 0;
    int i;
    if (argc != 3) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    if (!lex_valid_name(args[0]) || !lex_valid_name(args[1])) {
        out_error(out, ST_BAD_ID);
        return;
    }
    if (!dom_route_mode(args[2])) {
        out_error(out, ST_BAD_MODE);
        return;
    }
    memset(&result, 0, sizeof(result));
    if (!srch_route(engine->reg, args[0], args[1], args[2], &result)) {
        out_error(out, ST_NO_ROUTE);
        return;
    }
    path[0] = '\0';
    for (i = 0; i < result.node_count; ++i) {
        size_t length = strlen(result.nodes[i]);
        if (i > 0 && used < sizeof(path) - 1) {
            path[used++] = '>';
        }
        if (used + length < sizeof(path)) {
            memcpy(path + used, result.nodes[i], length);
            used += length;
            path[used] = '\0';
        }
    }
    out_add(out, "OK ROUTE %s %s %s cost=%" PRId64 " distance=%" PRId64
            " hops=%d path=%s", args[0], args[1], args[2], result.cost,
            result.distance, result.hops, path);
}

void ops_filter(Engine *engine, char **args, int argc, Output *out) {
    const char *allowed[] = {"from", "to", "min_quality", "max_traffic", "limit"};
    char *keys[MAX_TOKENS];
    char *vals[MAX_TOKENS];
    int field_count = 0;
    int i;
    int count;
    FilterCriteria criteria;
    Road rows[MAX_ROADS];
    StatusCode status;
    memset(&criteria, 0, sizeof(criteria));
    criteria.min_quality = 0;
    criteria.max_traffic = 100;
    criteria.limit = 5;
    status = lex_decode_fields(args, argc, allowed, 5, keys, vals, &field_count);
    if (status != ST_OK) {
        out_error(out, status);
        return;
    }
    for (i = 0; i < field_count; ++i) {
        if (strcmp(keys[i], "from") == 0) {
            if (!lex_valid_name(vals[i])) {
                out_error(out, ST_BAD_ID);
                return;
            }
            criteria.has_from = true;
            snprintf(criteria.from_node, sizeof(criteria.from_node), "%s", vals[i]);
        } else if (strcmp(keys[i], "to") == 0) {
            if (!lex_valid_name(vals[i])) {
                out_error(out, ST_BAD_ID);
                return;
            }
            criteria.has_to = true;
            snprintf(criteria.to_node, sizeof(criteria.to_node), "%s", vals[i]);
        } else if (strcmp(keys[i], "min_quality") == 0) {
            if (!lex_parse_int(vals[i], 0, 100, &criteria.min_quality)) {
                out_error(out, ST_BAD_ARG);
                return;
            }
        } else if (strcmp(keys[i], "max_traffic") == 0) {
            if (!lex_parse_int(vals[i], 0, 100, &criteria.max_traffic)) {
                out_error(out, ST_BAD_ARG);
                return;
            }
        } else if (!lex_parse_int(vals[i], 1, 50, &criteria.limit)) {
            out_error(out, ST_BAD_ARG);
            return;
        }
    }
    count = srch_filter(engine->reg, &criteria, rows, MAX_ROADS);
    out_add(out, "OK FILTER count=%d", count);
    for (i = 0; i < count; ++i) {
        char rendered[OUT_LINE_MAX];
        dom_render(&rows[i], rendered, sizeof(rendered));
        out_add(out, "ROAD %s", rendered);
    }
}

void ops_leaderboard(Engine *engine, char **args, int argc, Output *out) {
    int64_t limit;
    int count;
    int i;
    RankItem ranked[MAX_ROADS];
    if (argc != 2) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    if (!dom_rank_mode(args[0])) {
        out_error(out, ST_BAD_MODE);
        return;
    }
    if (!lex_parse_int(args[1], 1, 50, &limit)) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    count = srch_leaderboard(engine->reg, args[0], limit, ranked, MAX_ROADS);
    out_add(out, "OK LEADERBOARD %s count=%d", args[0], count);
    for (i = 0; i < count; ++i) {
        out_add(out, "RANK %d %s score=%" PRId64 " quality=%" PRId64
                " traffic=%" PRId64, i + 1, ranked[i].road.id,
                ranked[i].score, ranked[i].road.quality, ranked[i].road.traffic);
    }
}

void ops_rollback(Engine *engine, char **args, int argc, Output *out) {
    int64_t count;
    int undone_count = 0;
    int i;
    JournalEntry undone[MAX_HISTORY];
    StatusCode status;
    if (argc != 1) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    if (!lex_parse_int(args[0], 1, 1000, &count)) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    status = jrn_rewind(engine->journal, count, undone, &undone_count);
    if (status != ST_OK) {
        out_error(out, status);
        return;
    }
    for (i = 0; i < undone_count; ++i) {
        if (undone[i].kind == JK_ADD) {
            reg_remove(engine->reg, undone[i].road.id, NULL);
        } else if (undone[i].kind == JK_REMOVE) {
            reg_insert(engine->reg, &undone[i].road);
        } else {
            reg_replace(engine->reg, &undone[i].road);
        }
    }
    out_add(out, "OK ROLLBACK %" PRId64 " roads=%d", count, reg_size(engine->reg));
}

void ops_report(Engine *engine, char **args, int argc, Output *out) {
    ReportData data;
    char rendered[OUT_LINE_MAX];
    (void)args;
    if (argc != 0) {
        out_error(out, ST_BAD_ARG);
        return;
    }
    data = met_build(engine->reg);
    met_render(&data, rendered, sizeof(rendered));
    out_add(out, "%s", rendered);
}
