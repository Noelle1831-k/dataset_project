#include "common.h"

static void ops_commit(Engine *engine, Snapshot *snapshot, const char *op,
                       const char *ds_id) {
    reg_mark_mutation(engine->registry);
    jrn_record(&engine->journal, snapshot, op, ds_id);
}

void eng_init(Engine *engine, Registry *registry) {
    engine->registry = registry;
    jrn_init(&engine->journal);
}

void eng_free(Engine *engine) {
    jrn_free(&engine->journal);
}

void ops_register(Engine *engine, const char *ds_id, const char *label,
                  Reply *reply) {
    if (reg_has(engine->registry, ds_id)) {
        reply_add(reply, ERR_DUP_ID);
        return;
    }
    if (reg_size(engine->registry) >= DOM_MAX_DATASETS) {
        reply_add(reply, ERR_LIMIT);
        return;
    }
    Snapshot snapshot;
    reg_snapshot(engine->registry, &snapshot);
    reg_create(engine->registry, ds_id, label);
    ops_commit(engine, &snapshot, "REGISTER", ds_id);
    met_render_register(reply, ds_id, label);
}

void ops_add(Engine *engine, const char *ds_id, int64_t value, Reply *reply) {
    DomDataset *dataset = reg_find(engine->registry, ds_id);
    if (dataset == NULL) {
        reply_add(reply, ERR_NO_ID);
        return;
    }
    if (dataset->count >= DOM_MAX_OBSERVATIONS) {
        reply_add(reply, ERR_LIMIT);
        return;
    }
    Snapshot snapshot;
    reg_snapshot(engine->registry, &snapshot);
    if (!reg_add_value(engine->registry, dataset, value)) {
        reg_free_snapshot(&snapshot);
        reply_add(reply, ERR_LIMIT);
        return;
    }
    ops_commit(engine, &snapshot, "ADD", ds_id);
    met_render_add(reply, ds_id, value, dataset->count);
}

void ops_freq(Engine *engine, const char *ds_id, Reply *reply) {
    DomDataset *dataset = reg_find(engine->registry, ds_id);
    if (dataset == NULL) {
        reply_add(reply, ERR_NO_ID);
        return;
    }
    Row rows[DOM_MAX_OBSERVATIONS];
    size_t row_count = srch_frequency(dataset, rows, DOM_MAX_OBSERVATIONS);
    met_render_freq(reply, dataset, rows, row_count);
}

void ops_leaderboard(Engine *engine, const char *ds_id, size_t limit,
                     Reply *reply) {
    DomDataset *dataset = reg_find(engine->registry, ds_id);
    if (dataset == NULL) {
        reply_add(reply, ERR_NO_ID);
        return;
    }
    if (dataset->count == 0) {
        reply_add(reply, ERR_EMPTY);
        return;
    }
    Row rows[DOM_MAX_OBSERVATIONS];
    size_t row_count = srch_leaderboard(dataset, rows, DOM_MAX_OBSERVATIONS, limit);
    met_render_leaderboard(reply, dataset, rows, row_count, limit);
}

void ops_stats(Engine *engine, const char *ds_id, Reply *reply) {
    DomDataset *dataset = reg_find(engine->registry, ds_id);
    if (dataset == NULL) {
        reply_add(reply, ERR_NO_ID);
        return;
    }
    if (dataset->count == 0) {
        reply_add(reply, ERR_EMPTY);
        return;
    }
    Stats stats = met_compute(dataset);
    met_render_stats(reply, dataset, &stats);
}

void ops_filter(Engine *engine, const char *ds_id, int64_t low, int64_t high,
                Reply *reply) {
    if (low > high) {
        reply_add(reply, ERR_RANGE);
        return;
    }
    DomDataset *dataset = reg_find(engine->registry, ds_id);
    if (dataset == NULL) {
        reply_add(reply, ERR_NO_ID);
        return;
    }
    if (dataset->count == 0) {
        reply_add(reply, ERR_EMPTY);
        return;
    }
    Scan scan = srch_range(dataset, low, high);
    met_render_filter(reply, dataset, low, high, &scan);
}

void ops_inspect(Engine *engine, const char *ds_id, Reply *reply) {
    DomDataset *dataset = reg_find(engine->registry, ds_id);
    if (dataset == NULL) {
        reply_add(reply, ERR_NO_ID);
        return;
    }
    met_render_inspect(reply, dataset, engine->registry->revision,
                       jrn_depth(&engine->journal), jrn_last_op(&engine->journal));
}

void ops_rollback(Engine *engine, size_t count, Reply *reply) {
    size_t undone = jrn_undo(&engine->journal, engine->registry, count);
    met_render_rollback(reply, undone, engine->registry->revision);
}
