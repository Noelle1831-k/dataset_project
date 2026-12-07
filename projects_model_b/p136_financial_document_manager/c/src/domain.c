#include "common.h"

StatusCode dom_build(const char *id, const char *category, int64_t amount,
                     int64_t retention, int64_t security, Document *out) {
    if (id == NULL || category == NULL || amount < 0 || retention < 0 ||
        security < 1 || security > 5) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(Document));
    snprintf(out->id, sizeof(out->id), "%s", id);
    snprintf(out->category, sizeof(out->category), "%s", category);
    out->amount = amount;
    out->retention = retention;
    out->security = security;
    out->version = 1;
    return ST_OK;
}

StatusCode dom_revise(const Document *doc, int64_t amount, int64_t retention,
                      int64_t security, Document *out) {
    if (amount < 0 || retention < 0 || security < 1 || security > 5) {
        return ST_BAD_ARG;
    }
    *out = *doc;
    out->amount = amount;
    out->retention = retention;
    out->security = security;
    out->version = doc->version + 1;
    return ST_OK;
}

DocState dom_state(const Document *doc, int64_t day) {
    if (doc->retention < day) {
        return DOC_EXPIRED;
    }
    if (doc->retention == day) {
        return DOC_DUE;
    }
    return DOC_ACTIVE;
}

void dom_clone(const Document *source, Document *target) {
    *target = *source;
}
