#include "app.h"

static Camera build_camera(const char *cid, const char *zone, int tier,
                           int bitrate, int retention, int active) {
    Camera cam;
    memset(&cam, 0, sizeof(cam));
    memcpy(cam.cid, cid, strlen(cid) + 1);
    memcpy(cam.zone, zone, strlen(zone) + 1);
    cam.tier = tier;
    cam.bitrate = bitrate;
    cam.retention = retention;
    cam.active = active;
    cam.alerts = 0;
    cam.warns = 0;
    cam.sev_sum = 0;
    return cam;
}

void do_add(State *state, const TokenList *tokens, Result *out) {
    if (tokens->count != 7) {
        result_add(out, "ERR ARG_COUNT");
        return;
    }
    const char *cid = tokens->items[1];
    const char *zone = tokens->items[2];
    if (!is_valid_id(cid) || !is_valid_id(zone)) {
        result_add(out, "ERR BAD_ID");
        return;
    }
    Bounded tier = parse_bounded(tokens->items[3], 1, 5);
    if (!tier.ok) {
        result_add(out, "%s", tier.code);
        return;
    }
    Bounded bitrate = parse_bounded(tokens->items[4], 0, 100000);
    if (!bitrate.ok) {
        result_add(out, "%s", bitrate.code);
        return;
    }
    Bounded retention = parse_bounded(tokens->items[5], 0, 365);
    if (!retention.ok) {
        result_add(out, "%s", retention.code);
        return;
    }
    Bounded active = parse_bounded(tokens->items[6], 0, 1);
    if (!active.ok) {
        result_add(out, "%s", active.code);
        return;
    }
    if (state_find(state, cid) != NULL) {
        result_add(out, "ERR DUP_ID");
        return;
    }
    if (state_count(state) >= MAX_CAMS) {
        result_add(out, "ERR RANGE");
        return;
    }
    push_history(state);
    Camera cam = build_camera(cid, zone, tier.value, bitrate.value,
                              retention.value, active.value);
    state_add(state, &cam);
    result_add(out, "OK ADD %s", cid);
}

void do_update(State *state, const TokenList *tokens, Result *out) {
    if (tokens->count != 6) {
        result_add(out, "ERR ARG_COUNT");
        return;
    }
    const char *cid = tokens->items[1];
    if (!is_valid_id(cid)) {
        result_add(out, "ERR BAD_ID");
        return;
    }
    Bounded tier = parse_bounded(tokens->items[2], 1, 5);
    if (!tier.ok) {
        result_add(out, "%s", tier.code);
        return;
    }
    Bounded bitrate = parse_bounded(tokens->items[3], 0, 100000);
    if (!bitrate.ok) {
        result_add(out, "%s", bitrate.code);
        return;
    }
    Bounded retention = parse_bounded(tokens->items[4], 0, 365);
    if (!retention.ok) {
        result_add(out, "%s", retention.code);
        return;
    }
    Bounded active = parse_bounded(tokens->items[5], 0, 1);
    if (!active.ok) {
        result_add(out, "%s", active.code);
        return;
    }
    Camera *cam = state_find(state, cid);
    if (cam == NULL) {
        result_add(out, "ERR NO_ID");
        return;
    }
    push_history(state);
    cam->tier = tier.value;
    cam->bitrate = bitrate.value;
    cam->retention = retention.value;
    cam->active = active.value;
    result_add(out, "OK UPDATE %s", cid);
}

void do_del(State *state, const TokenList *tokens, Result *out) {
    if (tokens->count != 2) {
        result_add(out, "ERR ARG_COUNT");
        return;
    }
    const char *cid = tokens->items[1];
    if (!is_valid_id(cid)) {
        result_add(out, "ERR BAD_ID");
        return;
    }
    if (state_find(state, cid) == NULL) {
        result_add(out, "ERR NO_ID");
        return;
    }
    push_history(state);
    state_drop(state, cid);
    result_add(out, "OK DEL %s", cid);
}

void do_event(State *state, const TokenList *tokens, Result *out) {
    if (tokens->count != 4) {
        result_add(out, "ERR ARG_COUNT");
        return;
    }
    const char *cid = tokens->items[1];
    if (!is_valid_id(cid)) {
        result_add(out, "ERR BAD_ID");
        return;
    }
    if (!is_valid_kind(tokens->items[2])) {
        result_add(out, "ERR BAD_KIND");
        return;
    }
    Bounded severity = parse_bounded(tokens->items[3], 1, 10);
    if (!severity.ok) {
        result_add(out, "%s", severity.code);
        return;
    }
    Camera *cam = state_find(state, cid);
    if (cam == NULL) {
        result_add(out, "ERR NO_ID");
        return;
    }
    if (state->event_count >= MAX_EVENTS) {
        result_add(out, "ERR RANGE");
        return;
    }
    push_history(state);
    state_append_event(state, cam, severity.value);
    result_add(out, "OK EVENT %s %s", cid, cam_state(cam));
}
