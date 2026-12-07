#include "common.h"

static void reset_result(Result *result) {
    memset(result, 0, sizeof(Result));
    result->kind = RK_NONE;
}

static void fail_result(Result *result, const char *code) {
    reset_result(result);
    result->ok = false;
    result->error = code;
}

static void capture_state(const OpsEngine *engine, Snapshot *snapshot) {
    memset(snapshot, 0, sizeof(Snapshot));
    reg_copy_samples(&engine->registry, &snapshot->samples,
                     &snapshot->sample_count);
    memcpy(snapshot->model, engine->model.items,
           sizeof(ClassCentroid) * engine->model.len);
    snapshot->model_count = engine->model.len;
    snapshot->has_model = engine->has_model;
}

static void checkpoint(OpsEngine *engine) {
    Snapshot snapshot;
    capture_state(engine, &snapshot);
    jrn_record(&engine->journal, &snapshot);
    free(snapshot.samples);
}

void ops_init(OpsEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
    engine->model.len = 0;
    engine->has_model = false;
}

void ops_free(OpsEngine *engine) {
    reg_free(&engine->registry);
    jrn_free(&engine->journal);
}

void ops_register(OpsEngine *engine, const Sample *sample, Result *result) {
    if (reg_get(&engine->registry, sample->ident) != NULL) {
        fail_result(result, "EXISTS");
        return;
    }
    checkpoint(engine);
    reg_add(&engine->registry, sample);
    engine->has_model = false;
    reset_result(result);
    result->ok = true;
    result->kind = RK_REGISTER;
    strcpy(result->id, sample->ident);
    strcpy(result->label, sample->label);
    result->total = reg_count(&engine->registry);
}

void ops_update(OpsEngine *engine, const Sample *sample, Result *result) {
    if (reg_get(&engine->registry, sample->ident) == NULL) {
        fail_result(result, "NOT_FOUND");
        return;
    }
    checkpoint(engine);
    reg_update(&engine->registry, sample);
    engine->has_model = false;
    reset_result(result);
    result->ok = true;
    result->kind = RK_UPDATE;
    strcpy(result->id, sample->ident);
    strcpy(result->label, sample->label);
    result->total = reg_count(&engine->registry);
}

void ops_remove(OpsEngine *engine, const char *ident, Result *result) {
    if (reg_get(&engine->registry, ident) == NULL) {
        fail_result(result, "NOT_FOUND");
        return;
    }
    checkpoint(engine);
    reg_remove(&engine->registry, ident);
    engine->has_model = false;
    reset_result(result);
    result->ok = true;
    result->kind = RK_REMOVE;
    strcpy(result->id, ident);
    result->total = reg_count(&engine->registry);
}

void ops_train(OpsEngine *engine, Result *result) {
    const Sample *samples = reg_data(&engine->registry);
    size_t count = reg_count(&engine->registry);
    if (count == 0) {
        fail_result(result, "NO_DATA");
        return;
    }
    srch_rebuild_model(samples, count, &engine->model);
    engine->has_model = true;
    reset_result(result);
    result->ok = true;
    result->kind = RK_TRAIN;
    result->classes = engine->model.len;
    result->samples = count;
    result->accuracy_bps = met_accuracy_bps(samples, count, &engine->model);
}

void ops_predict(OpsEngine *engine, int64_t x, int64_t y, Result *result) {
    if (!engine->has_model) {
        fail_result(result, "NO_MODEL");
        return;
    }
    const char *label = NULL;
    int64_t distance = 0;
    srch_nearest(&engine->model, x, y, &label, &distance);
    reset_result(result);
    result->ok = true;
    result->kind = RK_PREDICT;
    if (label != NULL) {
        strcpy(result->label, label);
    }
    result->distance = distance;
    result->centroids = engine->model.len;
}

void ops_leaderboard(OpsEngine *engine, size_t limit, int min_count,
                     Result *result) {
    if (!engine->has_model) {
        fail_result(result, "NO_MODEL");
        return;
    }
    reset_result(result);
    result->ok = true;
    result->kind = RK_LEADERBOARD;
    result->row_count = srch_rank_classes(
        reg_data(&engine->registry), reg_count(&engine->registry),
        &engine->model, limit, min_count, result->rows);
}

void ops_rollback(OpsEngine *engine, size_t steps, Result *result) {
    Snapshot snapshot;
    size_t restored = jrn_restore(&engine->journal, steps, &snapshot);
    if (restored == 0) {
        fail_result(result, "NO_HISTORY");
        return;
    }
    reg_restore(&engine->registry, snapshot.samples, snapshot.sample_count);
    memcpy(engine->model.items, snapshot.model,
           sizeof(ClassCentroid) * snapshot.model_count);
    engine->model.len = snapshot.model_count;
    engine->has_model = snapshot.has_model;
    free(snapshot.samples);
    reset_result(result);
    result->ok = true;
    result->kind = RK_ROLLBACK;
    result->restored = restored;
    result->total = reg_count(&engine->registry);
    result->trained = engine->has_model;
}
