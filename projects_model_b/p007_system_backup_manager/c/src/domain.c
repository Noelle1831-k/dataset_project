#include "common.h"

static void dom_copy(char *dest, size_t cap, const char *source) {
    size_t length = strlen(source);
    if (length >= cap) {
        length = cap - 1;
    }
    memcpy(dest, source, length);
    dest[length] = '\0';
}

StatusCode dom_normalize_mode(const char *value, char out[5], char err[LEX_ERR_MAX]) {
    size_t length = strlen(value);
    if (length != 4) {
        snprintf(err, LEX_ERR_MAX, "BAD_MODE");
        return ST_BAD_ARG;
    }
    for (size_t i = 0; i < length; i++) {
        char c = value[i];
        if (c >= 'a' && c <= 'z') {
            c = (char)(c - 'a' + 'A');
        }
        out[i] = c;
    }
    out[length] = '\0';
    if (strcmp(out, "FULL") != 0 && strcmp(out, "INCR") != 0) {
        snprintf(err, LEX_ERR_MAX, "BAD_MODE");
        return ST_BAD_ARG;
    }
    return ST_OK;
}

int64_t dom_default_ratio(const char *mode) {
    return strcmp(mode, "FULL") == 0 ? 9000 : 3000;
}

StatusCode dom_build(const char *ident, const char *target, const char *mode,
                     int64_t size, int has_ratio, int64_t ratio, Archive *out,
                     char err[LEX_ERR_MAX]) {
    if (!lex_valid_id(ident)) {
        snprintf(err, LEX_ERR_MAX, "BAD_ID");
        return ST_BAD_ARG;
    }
    if (!lex_valid_target(target)) {
        snprintf(err, LEX_ERR_MAX, "BAD_TARGET");
        return ST_BAD_ARG;
    }
    char normalized[5];
    if (dom_normalize_mode(mode, normalized, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (size < 0 || size > DOM_SIZE_MAX) {
        snprintf(err, LEX_ERR_MAX, "RANGE");
        return ST_BAD_ARG;
    }
    int64_t effective_ratio = has_ratio ? ratio : dom_default_ratio(normalized);
    if (effective_ratio < 0 || effective_ratio > DOM_RATIO_MAX) {
        snprintf(err, LEX_ERR_MAX, "RANGE");
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(Archive));
    dom_copy(out->ident, sizeof(out->ident), ident);
    dom_copy(out->target, sizeof(out->target), target);
    dom_copy(out->mode, sizeof(out->mode), normalized);
    out->size = size;
    out->ratio = effective_ratio;
    return ST_OK;
}

int64_t dom_effective(const Archive *archive) {
    return (archive->size * archive->ratio) / 10000;
}

int64_t dom_restore_cost(const Archive *archive) {
    return (dom_effective(archive) * 3) / 2 + 7;
}

const char *dom_restore_status(int64_t cost, int has_budget, int64_t budget,
                               int64_t *remaining) {
    if (!has_budget || budget >= cost) {
        *remaining = 0;
        return "FULL";
    }
    if (budget <= 0) {
        *remaining = cost;
        return "BLOCKED";
    }
    *remaining = cost - budget;
    return "PARTIAL";
}
