#include "common.h"

static const char *const DOM_CLASSES[3] = {"HWY", "ART", "LOC"};
static const int64_t DOM_BASE[3] = {100, 60, 30};

int64_t dom_idiv(int64_t numerator, int64_t denominator)
{
    if (denominator == 0) {
        return 0;
    }
    return numerator / denominator;
}

static int64_t dom_base(const char *cls)
{
    int i;
    for (i = 0; i < 3; i++) {
        if (strcmp(cls, DOM_CLASSES[i]) == 0) {
            return DOM_BASE[i];
        }
    }
    return 0;
}

int64_t dom_speed(const Segment *seg)
{
    int64_t base = dom_base(seg->cls);
    int64_t congestion;
    int64_t condition;
    int64_t raw;
    if (base <= 0) {
        return 5;
    }
    congestion = 100 - dom_idiv(seg->flow, 10);
    condition = 50 + dom_idiv(seg->quality, 2);
    raw = dom_idiv(base * congestion * condition, 10000);
    return raw < 5 ? 5 : raw;
}

int64_t dom_travel_time(const Segment *seg)
{
    int64_t secs = dom_idiv(seg->length * 3600, dom_speed(seg));
    return secs > 0 ? secs : 1;
}

int64_t dom_weight(const Segment *seg, const char *pref)
{
    int64_t secs = dom_travel_time(seg);
    if (strcmp(pref, "SAFEST") == 0) {
        return secs * 2 + seg->accidents * 300 + (100 - seg->quality) * 50;
    }
    if (strcmp(pref, "BALANCED") == 0) {
        return secs + seg->accidents * 120 + (100 - seg->quality) * 20;
    }
    return secs;
}

bool dom_congested(const Segment *seg)
{
    return seg->flow >= 700;
}

StatusCode dom_build(const char *sid, const char *a, const char *b,
                     const char *cls, int64_t length, int64_t quality,
                     Segment *out)
{
    int i;
    bool known = false;
    if (sid[0] == '\0' || a[0] == '\0' || b[0] == '\0') {
        return ST_BAD_ARG;
    }
    if (strcmp(a, b) == 0 || strcmp(sid, a) == 0 || strcmp(sid, b) == 0) {
        return ST_BAD_ARG;
    }
    if (length < 1 || length > 100000) {
        return ST_RANGE;
    }
    if (quality < 0 || quality > 100) {
        return ST_RANGE;
    }
    for (i = 0; i < 3; i++) {
        if (strcmp(cls, DOM_CLASSES[i]) == 0) {
            known = true;
        }
    }
    if (!known) {
        return ST_BAD_ARG;
    }
    if (strlen(sid) >= sizeof(out->sid) || strlen(a) >= sizeof(out->a) ||
        strlen(b) >= sizeof(out->b) || strlen(cls) >= sizeof(out->cls)) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(Segment));
    strcpy(out->sid, sid);
    strcpy(out->a, a);
    strcpy(out->b, b);
    strcpy(out->cls, cls);
    out->length = length;
    out->flow = 0;
    out->accidents = 0;
    out->quality = quality;
    return ST_OK;
}

void dom_render(const Segment *seg, char *out, size_t cap)
{
    snprintf(out, cap,
             "SEG id=%s a=%s b=%s class=%s length=%" PRId64 " flow=%" PRId64
             " acc=%" PRId64 " quality=%" PRId64 " time=%" PRId64,
             seg->sid, seg->a, seg->b, seg->cls, seg->length, seg->flow,
             seg->accidents, seg->quality, dom_travel_time(seg));
}

Segment dom_copy(const Segment *seg)
{
    Segment copy;
    memcpy(&copy, seg, sizeof(Segment));
    return copy;
}
