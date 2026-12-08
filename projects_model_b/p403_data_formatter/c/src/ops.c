#include "common.h"

void ops_init(Engine *engine) {
    reg_init(&engine->registry);
}

void ops_free(Engine *engine) {
    reg_free(&engine->registry);
}

static const char *OPS_DEFINE_KEYS[] = { "id", "name", "cols" };
static const char *OPS_APPEND_KEYS[] = { "id", "vals" };
static const char *OPS_FILTER_KEYS[] = { "id", "col", "min", "max" };
static const char *OPS_FORMAT_KEYS[] = { "id", "action" };
static const char *OPS_FORMAT_OPTIONAL[] = { "col" };
static const char *OPS_ROLLBACK_KEYS[] = { "id", "steps" };
static const char *OPS_REPORT_KEYS[] = { "id" };
static const char *OPS_LEADER_KEYS[] = { "metric", "top" };

StatusCode ops_define(Engine *engine, const Params *params) {
    TokenList columns;
    Dataset dataset;
    Dataset *stored;
    StatusCode status = lex_require(params, OPS_DEFINE_KEYS, 3, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    status = lex_csv(lex_get(params, "cols"), FMT_MAX_COLS, &columns);
    if (status != ST_OK) {
        return status;
    }
    dom_init(&dataset);
    status = dom_build(&dataset, lex_get(params, "id"), lex_get(params, "name"), &columns);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(&engine->registry, &dataset);
    if (status != ST_OK) {
        dom_free(&dataset);
        return status;
    }
    stored = reg_at(&engine->registry, reg_count(&engine->registry) - 1);
    printf("OK DEFINE %s cols=%zu\n", stored->id, stored->ncols);
    return ST_OK;
}

StatusCode ops_append(Engine *engine, const Params *params) {
    Dataset *dataset;
    int64_t values[FMT_MAX_COLS];
    StatusCode status = lex_require(params, OPS_APPEND_KEYS, 2, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    dataset = reg_find(&engine->registry, lex_get(params, "id"));
    if (dataset == NULL) {
        return ST_NOT_FOUND;
    }
    status = lex_ints(lex_get(params, "vals"), dataset->ncols, values);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(dataset, "APPEND");
    if (status != ST_OK) {
        return status;
    }
    status = dom_append(dataset, values, dataset->ncols);
    if (status != ST_OK) {
        return status;
    }
    printf("OK APPEND %s rows=%zu\n", dataset->id, dataset->nrows);
    return ST_OK;
}

StatusCode ops_filter(Engine *engine, const Params *params) {
    Dataset *dataset;
    int64_t column;
    int64_t low;
    int64_t high;
    int64_t *cells = NULL;
    size_t nrows = 0;
    StatusCode status = lex_require(params, OPS_FILTER_KEYS, 4, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    dataset = reg_find(&engine->registry, lex_get(params, "id"));
    if (dataset == NULL) {
        return ST_NOT_FOUND;
    }
    status = lex_int(lex_get(params, "col"), &column);
    if (status != ST_OK || column < 0 || (size_t)column >= dataset->ncols) {
        return ST_BAD_ARG;
    }
    status = lex_int(lex_get(params, "min"), &low);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(lex_get(params, "max"), &high);
    if (status != ST_OK || low > high) {
        return ST_BAD_ARG;
    }
    status = srch_filter(dataset, (size_t)column, low, high, &cells, &nrows);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(dataset, "FILTER");
    if (status != ST_OK) {
        free(cells);
        return status;
    }
    dom_replace(dataset, cells, nrows);
    printf("OK FILTER %s kept=%zu\n", dataset->id, nrows);
    return ST_OK;
}

StatusCode ops_format(Engine *engine, const Params *params) {
    Dataset *dataset;
    const char *action;
    int64_t *cells = NULL;
    size_t nrows = 0;
    StatusCode status = lex_require(params, OPS_FORMAT_KEYS, 2, OPS_FORMAT_OPTIONAL, 1);
    if (status != ST_OK) {
        return status;
    }
    dataset = reg_find(&engine->registry, lex_get(params, "id"));
    if (dataset == NULL) {
        return ST_NOT_FOUND;
    }
    action = lex_get(params, "action");
    if (strcmp(action, "sort") == 0) {
        int64_t column;
        if (!lex_has(params, "col")) {
            return ST_BAD_ARG;
        }
        status = lex_int(lex_get(params, "col"), &column);
        if (status != ST_OK || column < 0 || (size_t)column >= dataset->ncols) {
            return ST_BAD_ARG;
        }
        status = srch_sort(dataset, (size_t)column, &cells, &nrows);
    } else if (strcmp(action, "dedupe") == 0) {
        if (lex_has(params, "col")) {
            return ST_BAD_ARG;
        }
        status = srch_dedupe(dataset, &cells, &nrows);
    } else if (strcmp(action, "reverse") == 0) {
        if (lex_has(params, "col")) {
            return ST_BAD_ARG;
        }
        status = srch_reverse(dataset, &cells, &nrows);
    } else {
        return ST_BAD_ARG;
    }
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(dataset, "FORMAT");
    if (status != ST_OK) {
        free(cells);
        return status;
    }
    dom_replace(dataset, cells, nrows);
    printf("OK FORMAT %s %s rows=%zu\n", dataset->id, action, nrows);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const Params *params) {
    Dataset *dataset;
    int64_t steps;
    int64_t version = 0;
    StatusCode status = lex_require(params, OPS_ROLLBACK_KEYS, 2, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    dataset = reg_find(&engine->registry, lex_get(params, "id"));
    if (dataset == NULL) {
        return ST_NOT_FOUND;
    }
    status = lex_int(lex_get(params, "steps"), &steps);
    if (status != ST_OK || steps < 0 || steps > FMT_MAX_SNAPSHOTS) {
        return ST_BAD_ARG;
    }
    status = jrn_rollback(dataset, steps, &version);
    if (status != ST_OK) {
        return status;
    }
    printf("OK ROLLBACK %s version=%" PRId64 "\n", dataset->id, version);
    return ST_OK;
}

StatusCode ops_report(Engine *engine, const Params *params) {
    Dataset *dataset;
    StatusCode status = lex_require(params, OPS_REPORT_KEYS, 1, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    dataset = reg_find(&engine->registry, lex_get(params, "id"));
    if (dataset == NULL) {
        return ST_NOT_FOUND;
    }
    return met_report(dataset);
}

StatusCode ops_leaderboard(Engine *engine, const Params *params) {
    const char *metric;
    int64_t top;
    RankedRow *ranked = NULL;
    size_t count = 0;
    size_t i;
    StatusCode status = lex_require(params, OPS_LEADER_KEYS, 2, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    metric = lex_get(params, "metric");
    if (strcmp(metric, "sum") != 0 && strcmp(metric, "rows") != 0 &&
        strcmp(metric, "unique") != 0) {
        return ST_BAD_ARG;
    }
    status = lex_int(lex_get(params, "top"), &top);
    if (status != ST_OK || top < 1 || top > 20) {
        return ST_BAD_ARG;
    }
    status = srch_rank(&engine->registry, metric, top, &ranked, &count);
    if (status != ST_OK) {
        return status;
    }
    printf("LEADERBOARD metric=%s count=%zu\n", metric, count);
    for (i = 0; i < count; i++) {
        printf("RANK pos=%zu id=%s value=%" PRId64 "\n", i + 1, ranked[i].id, ranked[i].value);
    }
    free(ranked);
    return ST_OK;
}
