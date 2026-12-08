#include "common.h"

const char *dom_status_code(StatusCode status) {
    switch (status) {
    case ST_OK:
        return "";
    case ST_BAD_ARG:
        return "ARG";
    case ST_RANGE:
        return "RANGE";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_EXISTS:
        return "EXISTS";
    case ST_EMPTY:
        return "EMPTY";
    }
    return "ARG";
}

StatusCode dom_validate_fields(int64_t start_ms, int64_t end_ms,
                               int priority, int64_t score_bp) {
    if (start_ms < 0 || end_ms > 86400000LL) {
        return ST_RANGE;
    }
    if (end_ms <= start_ms || end_ms - start_ms > 3600000LL) {
        return ST_RANGE;
    }
    if (priority < 0 || priority > 9) {
        return ST_BAD_ARG;
    }
    if (score_bp < 0 || score_bp > 10000LL) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode dom_make_clip(const char *id, const char *source,
                         int64_t start_ms, int64_t end_ms, int priority,
                         int64_t score_bp, Clip *out) {
    const StatusCode status = dom_validate_fields(
        start_ms, end_ms, priority, score_bp
    );
    if (status != ST_OK) {
        return status;
    }
    memset(out, 0, sizeof(Clip));
    memcpy(out->id, id, strlen(id) + 1);
    memcpy(out->source, source, strlen(source) + 1);
    out->start_ms = start_ms;
    out->end_ms = end_ms;
    out->priority = priority;
    out->score_bp = score_bp;
    return ST_OK;
}

int64_t dom_length_ms(const Clip *clip) {
    return clip->end_ms - clip->start_ms;
}

bool dom_is_long(const Clip *clip) {
    return dom_length_ms(clip) > 300000LL;
}
