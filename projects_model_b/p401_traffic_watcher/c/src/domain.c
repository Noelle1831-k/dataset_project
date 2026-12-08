#include "common.h"

static bool dom_validate(int64_t speed, int64_t flow, int64_t occ) {
    return speed >= 0 && speed <= 200 && flow >= 0 && flow <= 10000 &&
           occ >= 0 && occ <= 10000;
}

static int64_t dom_speed_gap(int64_t speed) {
    int64_t gap = 100 - speed;
    if (gap < 0) {
        gap = 0;
    }
    return gap > 100 ? 10000 : gap * 100;
}

static int64_t dom_flow_pressure(int64_t flow) {
    return flow > 5000 ? 10000 : flow * 2;
}

int64_t dom_score(int64_t speed, int64_t flow, int64_t occ) {
    int64_t raw = (occ * 6 + dom_speed_gap(speed) * 3 + dom_flow_pressure(flow)) / 10;
    return raw > 10000 ? 10000 : raw;
}

const char *dom_classify(int64_t score) {
    if (score < 2500) {
        return "FREE";
    }
    if (score < 5000) {
        return "BUSY";
    }
    if (score < 7500) {
        return "HEAVY";
    }
    return "GRIDLOCK";
}

bool dom_status_valid(const char *value) {
    return strcmp(value, "FREE") == 0 || strcmp(value, "BUSY") == 0 ||
           strcmp(value, "HEAVY") == 0 || strcmp(value, "GRIDLOCK") == 0;
}

StatusCode dom_build(const char *id, const char *name, int64_t speed,
                     int64_t flow, int64_t occ, Segment *out) {
    if (id[0] == '\0' || name[0] == '\0' ||
        strlen(id) + 1 > SEG_ID_CAP || strlen(name) + 1 > SEG_NAME_CAP ||
        !dom_validate(speed, flow, occ)) {
        return ST_RANGE;
    }
    memset(out, 0, sizeof(*out));
    memcpy(out->id, id, strlen(id) + 1);
    memcpy(out->name, name, strlen(name) + 1);
    out->speed = speed;
    out->flow = flow;
    out->occ = occ;
    out->score = dom_score(speed, flow, occ);
    snprintf(out->status, sizeof(out->status), "%s", dom_classify(out->score));
    return ST_OK;
}

StatusCode dom_update(const Segment *base, int64_t speed, int64_t flow,
                      int64_t occ, Segment *out) {
    if (!dom_validate(speed, flow, occ)) {
        return ST_RANGE;
    }
    *out = *base;
    out->speed = speed;
    out->flow = flow;
    out->occ = occ;
    out->score = dom_score(speed, flow, occ);
    snprintf(out->status, sizeof(out->status), "%s", dom_classify(out->score));
    return ST_OK;
}
