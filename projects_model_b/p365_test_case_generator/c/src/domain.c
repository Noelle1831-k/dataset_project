#include "common.h"

bool dom_kind_valid(const char *kind) {
    return strcmp(kind, "unit") == 0 || strcmp(kind, "integration") == 0
        || strcmp(kind, "edge") == 0 || strcmp(kind, "stress") == 0;
}

StatusCode dom_build(Suite *out, const char *sid, const char *kind, int64_t cases, int64_t coverage) {
    if (!dom_kind_valid(kind) || cases < 1 || cases > 100000 || coverage < 0 || coverage > 10000) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->sid, sid);
    strcpy(out->kind, kind);
    out->cases = cases;
    out->coverage = coverage;
    return ST_OK;
}

StatusCode dom_update(Suite *suite, const int64_t *cases, const int64_t *coverage) {
    if (cases != NULL && (*cases < 1 || *cases > 100000)) return ST_BAD_ARG;
    if (coverage != NULL && (*coverage < 0 || *coverage > 10000)) return ST_BAD_ARG;
    if (cases != NULL) suite->cases = *cases;
    if (coverage != NULL) suite->coverage = *coverage;
    return ST_OK;
}

Suite dom_clone_row(const Suite *source) {
    Suite copy;
    memcpy(&copy, source, sizeof(copy));
    return copy;
}
