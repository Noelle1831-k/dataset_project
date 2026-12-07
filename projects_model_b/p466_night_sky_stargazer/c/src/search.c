#include "common.h"

static bool srch_kind(const char *raw, char *out, size_t cap) {
    if (!lex_name(raw, out, cap, false)) return false;
    return strcmp(out, "STAR") == 0 || strcmp(out, "PLANET") == 0
        || strcmp(out, "GALAXY") == 0 || strcmp(out, "NEBULA") == 0;
}

StatusCode srch_parse(SearchSpec *spec, char **tokens, int n) {
    int i;
    memset(spec, 0, sizeof(*spec));
    for (i = 0; i < n; i++) {
        char *key = NULL, *value = NULL;
        if (!lex_pair(tokens[i], &key, &value)) return ST_SYNTAX;
        if (strcmp(key, "kind") == 0) {
            spec->has_kind = true;
            if (!srch_kind(value, spec->kind, sizeof(spec->kind))) return ST_BAD_ARG;
        } else if (strcmp(key, "constellation") == 0) {
            spec->has_constellation = true;
            if (!lex_name(value, spec->constellation, sizeof(spec->constellation), true))
                return ST_BAD_ARG;
        } else if (strcmp(key, "mag_min") == 0) {
            spec->has_mag_min = true;
            if (!lex_int(value, 0, 3000, &spec->mag_min)) return ST_BAD_ARG;
        } else if (strcmp(key, "mag_max") == 0) {
            spec->has_mag_max = true;
            if (!lex_int(value, 0, 3000, &spec->mag_max)) return ST_BAD_ARG;
        } else if (strcmp(key, "ra_min") == 0) {
            spec->has_ra_min = true;
            if (!lex_int(value, 0, 35999, &spec->ra_min)) return ST_BAD_ARG;
        } else if (strcmp(key, "ra_max") == 0) {
            spec->has_ra_max = true;
            if (!lex_int(value, 0, 35999, &spec->ra_max)) return ST_BAD_ARG;
        } else if (strcmp(key, "dec_min") == 0) {
            spec->has_dec_min = true;
            if (!lex_int(value, -9000, 9000, &spec->dec_min)) return ST_BAD_ARG;
        } else if (strcmp(key, "dec_max") == 0) {
            spec->has_dec_max = true;
            if (!lex_int(value, -9000, 9000, &spec->dec_max)) return ST_BAD_ARG;
        } else {
            return ST_BAD_FIELD;
        }
    }
    return ST_OK;
}

bool srch_matches(const Celestial *object, const SearchSpec *spec) {
    if (spec->has_kind && strcmp(object->kind, spec->kind) != 0) return false;
    if (spec->has_constellation && strcmp(object->constellation, spec->constellation) != 0)
        return false;
    if (spec->has_mag_min && object->magnitude < spec->mag_min) return false;
    if (spec->has_mag_max && object->magnitude > spec->mag_max) return false;
    if (spec->has_ra_min && object->ra < spec->ra_min) return false;
    if (spec->has_ra_max && object->ra > spec->ra_max) return false;
    if (spec->has_dec_min && object->dec < spec->dec_min) return false;
    if (spec->has_dec_max && object->dec > spec->dec_max) return false;
    return true;
}

static int srch_rank(const void *left, const void *right) {
    const Celestial *a = *(const Celestial *const *)left;
    const Celestial *b = *(const Celestial *const *)right;
    if (a->magnitude != b->magnitude) return a->magnitude < b->magnitude ? -1 : 1;
    return strcmp(a->id, b->id);
}

int srch_filter(const Registry *registry, const SearchSpec *spec,
                const Celestial **out, int cap) {
    int i, count = 0;
    for (i = 0; i < registry->count && count < cap; i++) {
        if (srch_matches(&registry->items[i], spec)) out[count++] = &registry->items[i];
    }
    qsort(out, (size_t)count, sizeof(*out), srch_rank);
    return count;
}

int srch_topk(const Registry *registry, int limit, const Celestial **out, int cap) {
    int i, count = 0;
    for (i = 0; i < registry->count && count < cap; i++) out[count++] = &registry->items[i];
    qsort(out, (size_t)count, sizeof(*out), srch_rank);
    return count < limit ? count : limit;
}
