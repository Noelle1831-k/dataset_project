#include "common.h"

bool dom_build_feed(const char *cam_raw, const char *zone_raw, const char *fps_raw,
                    const char *conf_raw, Feed *out, Err *err)
{
    Feed feed;
    memset(&feed, 0, sizeof(feed));
    if (!lex_label(cam_raw, "cam", feed.id, sizeof(feed.id), err)) {
        return false;
    }
    if (!lex_label(zone_raw, "zone", feed.zone, sizeof(feed.zone), err)) {
        return false;
    }
    if (!lex_int(fps_raw, FPS_MIN, FPS_MAX, "fps", &feed.fps, err)) {
        return false;
    }
    if (!lex_int(conf_raw, 0, CONF_MAX, "conf", &feed.conf, err)) {
        return false;
    }
    *out = feed;
    return true;
}

bool dom_window(const char *cls_raw, const char *conf_raw, const char *count_raw,
                const char *dwell_raw, const char *motion_raw, Window *out, Err *err)
{
    Window window;
    memset(&window, 0, sizeof(window));
    if (!lex_label(cls_raw, "cls", window.cls, sizeof(window.cls), err)) {
        return false;
    }
    if (!lex_int(conf_raw, 0, CONF_MAX, "conf", &window.conf, err)) {
        return false;
    }
    if (!lex_int(count_raw, 0, COUNT_MAX, "count", &window.count, err)) {
        return false;
    }
    if (!lex_int(dwell_raw, 0, DWELL_MAX, "dwell", &window.dwell, err)) {
        return false;
    }
    if (!lex_int(motion_raw, 0, MOTION_MAX, "motion", &window.motion, err)) {
        return false;
    }
    *out = window;
    return true;
}

Agg *dom_aggregate(Feed *feed, const char *cls)
{
    int index;
    Agg *slot;
    for (index = 0; index < feed->nagg; index += 1) {
        if (strcmp(feed->aggs[index].cls, cls) == 0) {
            return &feed->aggs[index];
        }
    }
    if (feed->nagg >= MAX_AGGS) {
        return &feed->aggs[MAX_AGGS - 1];
    }
    slot = &feed->aggs[feed->nagg];
    memset(slot, 0, sizeof(*slot));
    snprintf(slot->cls, sizeof(slot->cls), "%s", cls);
    feed->nagg += 1;
    return slot;
}

void dom_totals(const Feed *feed, const char *cls, int64_t values[3])
{
    int index;
    if (cls == NULL) {
        values[0] = feed->count;
        values[1] = feed->dwell;
        values[2] = feed->motion;
        return;
    }
    values[0] = 0;
    values[1] = 0;
    values[2] = 0;
    for (index = 0; index < feed->nagg; index += 1) {
        if (strcmp(feed->aggs[index].cls, cls) == 0) {
            values[0] = feed->aggs[index].count;
            values[1] = feed->aggs[index].dwell;
            values[2] = feed->aggs[index].motion;
            return;
        }
    }
}

bool dom_accepts(const Feed *feed, int64_t obs)
{
    return obs >= feed->conf;
}
