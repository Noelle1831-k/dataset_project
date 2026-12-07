#include "common.h"

static void copy_text(char *dst, size_t size, const char *src) {
    size_t len = strlen(src);
    if (len >= size) len = size - 1;
    memcpy(dst, src, len);
    dst[len] = '\0';
}

static const char *KIND_NAMES[] = {"BOARD", "CARD", "TOKEN", "TILE", "DIE"};
static const char *STATUS_NAMES[] = {"DRAFT", "REVIEW", "APPROVED", "ARCHIVED"};

bool dom_is_kind(const char *value) {
    for (size_t i = 0; i < 5; ++i) if (strcmp(value, KIND_NAMES[i]) == 0) return true;
    return false;
}

bool dom_is_status(const char *value) {
    for (size_t i = 0; i < 4; ++i) if (strcmp(value, STATUS_NAMES[i]) == 0) return true;
    return false;
}

bool dom_transition_ok(const char *from, const char *to) {
    if (strcmp(from, to) == 0) return true;
    if (strcmp(from, "DRAFT") == 0) return strcmp(to, "REVIEW") == 0;
    if (strcmp(from, "REVIEW") == 0) return strcmp(to, "DRAFT") == 0 || strcmp(to, "APPROVED") == 0;
    if (strcmp(from, "APPROVED") == 0) return strcmp(to, "ARCHIVED") == 0;
    return false;
}

static bool bounded(const char *raw, int64_t low, int64_t high, int64_t *out) {
    return raw != NULL && lex_decode_int(raw, out) && *out >= low && *out <= high;
}

StatusCode dom_build_asset(const char *id, const Fields *fields, Asset *out) {
    memset(out, 0, sizeof(*out));
    copy_text(out->id, sizeof(out->id), id);
    const char *kind = lex_field(fields, "kind");
    if (kind == NULL) return ST_BAD_ARG;
    lex_upper(kind, out->kind, sizeof(out->kind));
    if (!dom_is_kind(out->kind)) return ST_BAD_ARG;
    if (!bounded(lex_field(fields, "palette"), 0, 255, &out->palette)) return ST_BAD_ARG;
    if (!bounded(lex_field(fields, "complexity"), 1, 100, &out->complexity)) return ST_BAD_ARG;
    if (!bounded(lex_field(fields, "score"), 0, 1000, &out->score)) return ST_BAD_ARG;
    const char *status = lex_field(fields, "status");
    lex_upper(status == NULL ? "DRAFT" : status, out->status, sizeof(out->status));
    if (!dom_is_status(out->status)) return ST_BAD_ARG;
    out->rev = 1;
    return ST_OK;
}

StatusCode dom_apply_update(const Asset *asset, const Fields *fields, Asset *out) {
    *out = *asset;
    if (lex_field(fields, "kind") != NULL) return ST_BAD_ARG;
    const char *raw = lex_field(fields, "palette");
    if (raw != NULL && !bounded(raw, 0, 255, &out->palette)) return ST_BAD_ARG;
    raw = lex_field(fields, "complexity");
    if (raw != NULL && !bounded(raw, 1, 100, &out->complexity)) return ST_BAD_ARG;
    raw = lex_field(fields, "score");
    if (raw != NULL && !bounded(raw, 0, 1000, &out->score)) return ST_BAD_ARG;
    raw = lex_field(fields, "status");
    if (raw != NULL) {
        lex_upper(raw, out->status, sizeof(out->status));
        if (!dom_is_status(out->status)) return ST_BAD_ARG;
        if (!dom_transition_ok(asset->status, out->status)) return ST_STATE;
    }
    out->rev = asset->rev + 1;
    return ST_OK;
}

int64_t dom_alert_weight(const Asset *asset) {
    int64_t total = 0;
    if (asset->score < 250) total += 1;
    if (asset->complexity >= 90) total += 1;
    return total;
}
