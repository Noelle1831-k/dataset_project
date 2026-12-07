#include "common.h"

void out_init(OutLines *out)
{
    out->count = 0;
}

void out_add(OutLines *out, const char *text)
{
    if (out->count >= MAX_OUT_LINES) return;
    snprintf(out->lines[out->count], MAX_OUT_LINE, "%s", text);
    ++out->count;
}

void out_printf(OutLines *out, const char *format, ...)
{
    va_list args;
    if (out->count >= MAX_OUT_LINES) return;
    va_start(args, format);
    vsnprintf(out->lines[out->count], MAX_OUT_LINE, format, args);
    va_end(args);
    ++out->count;
}

StatusCode ops_register(Engine *engine, const char *id, const int *notes, int count, OutLines *out)
{
    StatusCode status;
    Track track;
    if (reg_contains(&engine->registry, id)) return ST_CONFLICT;
    status = dom_build_track(id, notes, count, &track);
    if (status != ST_OK) return status;
    status = jrn_record(&engine->journal, "REGISTER", NULL, false,
                        engine->registry.revision, id);
    if (status != ST_OK) return status;
    status = reg_add(&engine->registry, &track);
    if (status != ST_OK) {
        --engine->journal.count;
        return status;
    }
    reg_bump_revision(&engine->registry);
    out_printf(out, "OK REGISTER id=%s notes=%d", id, count);
    return ST_OK;
}

StatusCode ops_update(Engine *engine, const char *id, const int *notes, int count, OutLines *out)
{
    Track *prior = reg_find(&engine->registry, id);
    StatusCode status;
    if (prior == NULL) return ST_NOT_FOUND;
    if (count < 1 || count > MAX_NOTES) return ST_BAD_ARG;
    status = jrn_record(&engine->journal, "UPDATE", prior, true,
                        engine->registry.revision, id);
    if (status != ST_OK) return status;
    reg_update_notes(&engine->registry, id, notes, count);
    reg_bump_revision(&engine->registry);
    out_printf(out, "OK UPDATE id=%s notes=%d", id, count);
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const char *id, OutLines *out)
{
    Track *prior = reg_find(&engine->registry, id);
    StatusCode status;
    if (prior == NULL) return ST_NOT_FOUND;
    status = jrn_record(&engine->journal, "REMOVE", prior, true,
                        engine->registry.revision, id);
    if (status != ST_OK) return status;
    reg_drop(&engine->registry, id);
    reg_bump_revision(&engine->registry);
    out_printf(out, "OK REMOVE id=%s", id);
    return ST_OK;
}

StatusCode ops_analyze(Engine *engine, const char *id, OutLines *out)
{
    Track *track = reg_find(&engine->registry, id);
    Analysis result;
    StatusCode status;
    char signature[16];
    char key[24];
    if (track == NULL) return ST_NOT_FOUND;
    status = jrn_record(&engine->journal, "ANALYZE", track, true,
                        engine->registry.revision, id);
    if (status != ST_OK) return status;
    met_infer(track->notes, track->note_count, &result);
    track->analyzed = true;
    track->tonic = result.tonic;
    snprintf(track->mode, sizeof(track->mode), "%s", result.mode);
    track->confidence = result.confidence;
    track->signature = result.signature;
    reg_bump_revision(&engine->registry);
    met_key_token(result.tonic, result.mode, key, sizeof(key));
    dom_signature_text(result.signature, signature, sizeof(signature));
    out_printf(out, "OK ANALYZE id=%s key=%s signature=%s confidence_bp=%d "
                      "notes=%d unique=%d tonic_hits=%d",
               id, key, signature, result.confidence, track->note_count,
               result.unique_degrees, result.tonic_hits);
    return ST_OK;
}

StatusCode ops_filter(Engine *engine, bool mode_set, const char *mode,
                      bool tonic_set, int tonic, int min_confidence, OutLines *out)
{
    const Track *rows[MAX_ENTITIES];
    MetricSummary summary;
    char ids[MAX_OUT_LINE];
    size_t used = 0;
    int count;
    int index;
    count = srch_filter(&engine->registry, mode_set, mode, tonic_set, tonic,
                        min_confidence, rows, MAX_ENTITIES);
    met_rollup(rows, count, &summary);
    ids[0] = '\0';
    for (index = 0; index < count; ++index) {
        int wrote;
        size_t space = sizeof(ids) - used;
        if (space == 0) break;
        wrote = snprintf(ids + used, space, "%s%s", index == 0 ? "" : ",", rows[index]->id);
        if (wrote < 0) break;
        used += (size_t)wrote;
        if (used >= sizeof(ids)) used = sizeof(ids) - 1;
    }
    if (count == 0) snprintf(ids, sizeof(ids), "none");
    out_printf(out, "OK FILTER count=%d ids=%s avg_bp=%d median_bp=%d p90_bp=%d outliers=%d",
               count, ids, summary.avg, summary.median, summary.p90, summary.outliers);
    return ST_OK;
}

StatusCode ops_leaderboard(Engine *engine, int limit, bool mode_set, const char *mode, OutLines *out)
{
    const Track *rows[MAX_OUT_LINES - 1];
    int count = srch_leaderboard(&engine->registry, limit, mode_set, mode,
                                 rows, MAX_OUT_LINES - 1);
    int index;
    out_printf(out, "OK LEADERBOARD count=%d", count);
    for (index = 0; index < count; ++index) {
        char signature[16];
        char key[24];
        met_key_token(rows[index]->tonic, rows[index]->mode, key, sizeof(key));
        dom_signature_text(rows[index]->signature, signature, sizeof(signature));
        out_printf(out, "ROW rank=%d id=%s key=%s signature=%s confidence_bp=%d notes=%d",
                   index + 1, rows[index]->id, key, signature,
                   rows[index]->confidence, rows[index]->note_count);
    }
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, int steps, OutLines *out)
{
    int64_t revision = 0;
    StatusCode status = jrn_rollback(&engine->journal, &engine->registry, steps, &revision);
    if (status != ST_OK) return status;
    out_printf(out, "OK ROLLBACK steps=%d revision=%" PRId64 " active=%d",
               steps, revision, reg_count(&engine->registry));
    return ST_OK;
}
