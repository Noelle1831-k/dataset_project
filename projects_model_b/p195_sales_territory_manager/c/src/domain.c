#include "common.h"

bool dom_make_rep(const char *rep_id, const char *name, const char *region,
                  int64_t quota, Representative *out) {
    char code[9];
    if (!lex_valid_ident(rep_id) || !lex_valid_name(name)) {
        return false;
    }
    if (!lex_normalize_region(region, code, sizeof(code))) {
        return false;
    }
    if (quota < 0 || quota > MAX_INT) {
        return false;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->rep_id, sizeof(out->rep_id), "%s", rep_id);
    snprintf(out->name, sizeof(out->name), "%s", name);
    snprintf(out->region, sizeof(out->region), "%s", code);
    out->quota = quota;
    out->used = true;
    return true;
}

bool dom_make_territory(const char *territory_id, const char *rep_id,
                        const char *region, int64_t potential, int64_t target,
                        int64_t actual, Territory *out) {
    char code[9];
    if (!lex_valid_ident(territory_id) || !lex_valid_ident(rep_id)) {
        return false;
    }
    if (!lex_normalize_region(region, code, sizeof(code))) {
        return false;
    }
    if (potential < 0 || target < 1 || actual < 0) {
        return false;
    }
    if (potential > MAX_INT || target > MAX_INT || actual > MAX_INT) {
        return false;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->territory_id, sizeof(out->territory_id), "%s", territory_id);
    snprintf(out->rep_id, sizeof(out->rep_id), "%s", rep_id);
    snprintf(out->region, sizeof(out->region), "%s", code);
    out->potential = potential;
    out->target = target;
    out->actual = actual;
    snprintf(out->status, sizeof(out->status), "%s", "active");
    out->used = true;
    return true;
}

int64_t dom_score(const Territory *territory) {
    return territory->actual * 10000 / territory->target;
}

void dom_format(const Territory *territory, char *out, size_t cap) {
    snprintf(out, cap, "%s %s %s %" PRId64 " %" PRId64 " %" PRId64 " %s %" PRId64,
             territory->territory_id, territory->rep_id, territory->region,
             territory->potential, territory->target, territory->actual,
             territory->status, dom_score(territory));
}
