#include "common.h"

static const char * const REG_FIELDS[5] = {
    "id", "width", "height", "subject_px", "bg_style"
};
static const char * const MASK_FIELDS[6] = {
    "id", "x", "y", "w", "h", "op"
};
static const char * const REPLACE_FIELDS[2] = {"id", "bg_style"};
static const char * const REFINE_FIELDS[3] = {"id", "radius", "tolerance"};
static const char * const ROLLBACK_FIELDS[2] = {"id", "steps"};
static const char * const MASK_OPS[2] = {"add", "cut"};

static StatusCode ops_fail(OperationResult *result, StatusCode status) {
    result->status = status;
    result->line_count = 0;
    return status;
}

static void ops_add_alert(OperationResult *result, const Photo *photo) {
    if (photo->score < 5000 && result->line_count < MAX_RESULT_LINES) {
        snprintf(result->lines[result->line_count++], RESULT_LINE_CAP,
                 "%s", "ALERT LOW_CONFIDENCE");
    }
}

static void ops_commit(Photo *photo, Journal *journal) {
    photo->version += 1;
    snprintf(photo->state, sizeof(photo->state), "%s", "edited");
    (void)jrn_record(journal, photo);
}

static StatusCode ops_resolve(Registry *registry, const ParsedLine *parsed,
                              Photo **photo) {
    const char *photo_id = lex_get(parsed, "id");
    if (!lex_identifier(photo_id)) {
        return ST_BAD_ARG;
    }
    *photo = reg_get(registry, photo_id);
    return *photo == NULL ? ST_NOT_FOUND : ST_OK;
}

StatusCode ops_register(Registry *registry, Journal *journal,
                        const ParsedLine *parsed, OperationResult *result) {
    StatusCode status = lex_check_keys(parsed, REG_FIELDS, 5);
    if (status != ST_OK) {
        return ops_fail(result, status);
    }
    status = lex_require_keys(parsed, REG_FIELDS, 5);
    if (status != ST_OK) {
        return ops_fail(result, status);
    }
    const char *photo_id = lex_get(parsed, "id");
    if (!lex_identifier(photo_id)) {
        return ops_fail(result, ST_BAD_ARG);
    }
    int64_t width = 0, height = 0, subject_px = 0;
    status = lex_decode_int(lex_get(parsed, "width"), 1, MAX_SIDE, &width);
    if (status != ST_OK) {
        return ops_fail(result, status);
    }
    status = lex_decode_int(lex_get(parsed, "height"), 1, MAX_SIDE, &height);
    if (status != ST_OK) {
        return ops_fail(result, status);
    }
    status = lex_decode_int(lex_get(parsed, "subject_px"), 0,
                            width * height, &subject_px);
    if (status != ST_OK) {
        return ops_fail(result, status);
    }
    char style[16];
    status = lex_decode_enum(lex_get(parsed, "bg_style"), BG_STYLES, 3,
                             style, sizeof(style));
    if (status != ST_OK) {
        return ops_fail(result, status);
    }
    if (reg_get(registry, photo_id) != NULL) {
        return ops_fail(result, ST_DUP_ID);
    }
    Photo photo;
    dom_make_photo(&photo, photo_id, width, height, subject_px, style);
    if (!reg_add(registry, &photo)) {
        return ops_fail(result, ST_RANGE);
    }
    (void)jrn_record(journal, &photo);
    int64_t base = dom_coverage_bp(subject_px, width * height);
    result->status = ST_OK;
    result->line_count = 1;
    snprintf(result->lines[0], RESULT_LINE_CAP,
             "OK REGISTER id=%s score=%" PRId64 " coverage_bp=%" PRId64,
             photo.photo_id, photo.score, base);
    return ST_OK;
}

StatusCode ops_mask(Registry *registry, Journal *journal,
                    const ParsedLine *parsed, OperationResult *result) {
    StatusCode status = lex_check_keys(parsed, MASK_FIELDS, 6);
    if (status != ST_OK) {
        return ops_fail(result, status);
    }
    status = lex_require_keys(parsed, MASK_FIELDS, 6);
    if (status != ST_OK) {
        return ops_fail(result, status);
    }
    Photo *photo = NULL;
    status = ops_resolve(registry, parsed, &photo);
    if (status != ST_OK) {
        return ops_fail(result, status);
    }
    int64_t x = 0, y = 0, w = 0, h = 0;
    status = lex_decode_int(lex_get(parsed, "x"), 0, MAX_SIDE - 1, &x);
    if (status != ST_OK) return ops_fail(result, status);
    status = lex_decode_int(lex_get(parsed, "y"), 0, MAX_SIDE - 1, &y);
    if (status != ST_OK) return ops_fail(result, status);
    status = lex_decode_int(lex_get(parsed, "w"), 1, MAX_SIDE, &w);
    if (status != ST_OK) return ops_fail(result, status);
    status = lex_decode_int(lex_get(parsed, "h"), 1, MAX_SIDE, &h);
    if (status != ST_OK) return ops_fail(result, status);
    char operation[8];
    status = lex_decode_enum(lex_get(parsed, "op"), MASK_OPS, 2,
                             operation, sizeof(operation));
    if (status != ST_OK) return ops_fail(result, status);
    if (x >= photo->width || y >= photo->height) {
        return ops_fail(result, ST_RANGE);
    }
    int64_t right = photo->width < x + w ? photo->width : x + w;
    int64_t bottom = photo->height < y + h ? photo->height : y + h;
    int64_t area = (right - x) * (bottom - y);
    if (area <= 0) {
        return ops_fail(result, ST_RANGE);
    }
    if (strcmp(operation, "add") == 0) {
        int64_t total = dom_total_px(photo);
        photo->mask_px = photo->mask_px + area < total
                             ? photo->mask_px + area : total;
    } else {
        photo->mask_px = photo->mask_px > area ? photo->mask_px - area : 0;
    }
    photo->score = dom_score_for_mask(photo->mask_px, photo->subject_px);
    ops_commit(photo, journal);
    result->status = ST_OK;
    result->line_count = 1;
    snprintf(result->lines[0], RESULT_LINE_CAP,
             "OK MASK id=%s mask_px=%" PRId64 " score=%" PRId64 " state=%s",
             photo->photo_id, photo->mask_px, photo->score, photo->state);
    ops_add_alert(result, photo);
    return ST_OK;
}

StatusCode ops_replace(Registry *registry, Journal *journal,
                       const ParsedLine *parsed, OperationResult *result) {
    StatusCode status = lex_check_keys(parsed, REPLACE_FIELDS, 2);
    if (status != ST_OK) return ops_fail(result, status);
    status = lex_require_keys(parsed, REPLACE_FIELDS, 2);
    if (status != ST_OK) return ops_fail(result, status);
    Photo *photo = NULL;
    status = ops_resolve(registry, parsed, &photo);
    if (status != ST_OK) return ops_fail(result, status);
    char style[16];
    status = lex_decode_enum(lex_get(parsed, "bg_style"), BG_STYLES, 3,
                             style, sizeof(style));
    if (status != ST_OK) return ops_fail(result, status);
    if (photo->mask_px == 0) return ops_fail(result, ST_EMPTY);
    snprintf(photo->bg_style, sizeof(photo->bg_style), "%s", style);
    ops_commit(photo, journal);
    int64_t replaced = dom_total_px(photo) - photo->mask_px;
    result->status = ST_OK;
    result->line_count = 1;
    snprintf(result->lines[0], RESULT_LINE_CAP,
             "OK REPLACE id=%s bg_style=%s replaced_px=%" PRId64
             " score=%" PRId64,
             photo->photo_id, style, replaced, photo->score);
    ops_add_alert(result, photo);
    return ST_OK;
}

StatusCode ops_refine(Registry *registry, Journal *journal,
                      const ParsedLine *parsed, OperationResult *result) {
    StatusCode status = lex_check_keys(parsed, REFINE_FIELDS, 3);
    if (status != ST_OK) return ops_fail(result, status);
    status = lex_require_keys(parsed, REFINE_FIELDS, 3);
    if (status != ST_OK) return ops_fail(result, status);
    Photo *photo = NULL;
    status = ops_resolve(registry, parsed, &photo);
    if (status != ST_OK) return ops_fail(result, status);
    int64_t radius = 0, tolerance = 0;
    status = lex_decode_int(lex_get(parsed, "radius"), 0, 20, &radius);
    if (status != ST_OK) return ops_fail(result, status);
    status = lex_decode_int(lex_get(parsed, "tolerance"), 0, 100, &tolerance);
    if (status != ST_OK) return ops_fail(result, status);
    photo->radius = radius;
    photo->tolerance = tolerance;
    photo->score = dom_score_after_refine(photo->score, radius, tolerance);
    ops_commit(photo, journal);
    result->status = ST_OK;
    result->line_count = 1;
    snprintf(result->lines[0], RESULT_LINE_CAP,
             "OK REFINE id=%s radius=%" PRId64 " tolerance=%" PRId64
             " score=%" PRId64,
             photo->photo_id, radius, tolerance, photo->score);
    ops_add_alert(result, photo);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal,
                        const ParsedLine *parsed, OperationResult *result) {
    StatusCode status = lex_check_keys(parsed, ROLLBACK_FIELDS, 2);
    if (status != ST_OK) return ops_fail(result, status);
    Photo *photo = NULL;
    status = ops_resolve(registry, parsed, &photo);
    if (status != ST_OK) return ops_fail(result, status);
    const char *step_text = lex_get(parsed, "steps");
    if (step_text == NULL) step_text = "1";
    int64_t steps = 0;
    status = lex_decode_int(step_text, 1, MAX_STEPS, &steps);
    if (status != ST_OK) return ops_fail(result, status);
    Photo snapshot;
    if (!jrn_rewind(journal, photo->photo_id, steps, &snapshot)) {
        return ops_fail(result, ST_VERSION);
    }
    (void)reg_replace(registry, &snapshot);
    result->status = ST_OK;
    result->line_count = 1;
    snprintf(result->lines[0], RESULT_LINE_CAP,
             "OK ROLLBACK id=%s version=%" PRId64 " state=%s score=%" PRId64
             " mask_px=%" PRId64,
             snapshot.photo_id, snapshot.version, snapshot.state,
             snapshot.score, snapshot.mask_px);
    return ST_OK;
}
