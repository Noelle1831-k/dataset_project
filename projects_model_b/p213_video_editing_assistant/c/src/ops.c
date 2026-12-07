#include "common.h"

void ops_init(OpsContext *ctx, Registry *reg) {
    ctx->reg = reg;
    jrn_init(&ctx->journal);
}

static void mark(OpsContext *ctx) {
    Snapshot snapshot;
    reg_snapshot(ctx->reg, &snapshot);
    jrn_record(&ctx->journal, &snapshot);
}

StatusCode ops_register(OpsContext *ctx, const char *cid, int64_t dur,
                        int64_t quality, int64_t motion, int64_t tilt,
                        char *line, size_t cap) {
    if (reg_has(ctx->reg, cid)) return ST_DUP_ID;
    Clip clip;
    StatusCode status = dom_make_clip(cid, dur, quality, motion, tilt, &clip);
    if (status != ST_OK) return status;
    mark(ctx);
    reg_add(ctx->reg, &clip);
    snprintf(line, cap, "OK REGISTERED id=%s score=%" PRId64 " action=%s",
             cid, clip.score, clip.action);
    return ST_OK;
}

StatusCode ops_update(OpsContext *ctx, const char *cid, bool has_quality,
                      int64_t quality, bool has_motion, int64_t motion,
                      bool has_tilt, int64_t tilt, char *line, size_t cap) {
    if (!reg_has(ctx->reg, cid)) return ST_NOT_FOUND;
    Clip clip;
    StatusCode status = dom_update_clip(reg_get(ctx->reg, cid), has_quality, quality,
                                        has_motion, motion, has_tilt, tilt, &clip);
    if (status != ST_OK) return status;
    mark(ctx);
    reg_replace(ctx->reg, &clip);
    snprintf(line, cap, "OK UPDATED id=%s score=%" PRId64 " action=%s",
             cid, clip.score, clip.action);
    return ST_OK;
}

StatusCode ops_remove(OpsContext *ctx, const char *cid, char *line, size_t cap) {
    if (!reg_has(ctx->reg, cid)) return ST_NOT_FOUND;
    mark(ctx);
    reg_drop(ctx->reg, cid);
    snprintf(line, cap, "OK REMOVED id=%s", cid);
    return ST_OK;
}

StatusCode ops_rollback(OpsContext *ctx, int64_t steps, char *line, size_t cap) {
    Snapshot snapshot;
    StatusCode status = jrn_undo(&ctx->journal, steps, &snapshot);
    if (status != ST_OK) return status;
    reg_restore(ctx->reg, &snapshot);
    snprintf(line, cap, "OK ROLLBACK steps=%" PRId64 " restored=%d",
             steps, reg_size(ctx->reg));
    return ST_OK;
}
