#include "common.h"

static bool fail_with(Err *err, StatusCode code, const char *detail)
{
    err_set(err, code, detail);
    return false;
}

static bool bad_field(Err *err, const char *field)
{
    char detail[96];
    snprintf(detail, sizeof(detail), "field=%s", field);
    return fail_with(err, ST_BAD_ARG, detail);
}

static bool no_id(Err *err, const char *cam)
{
    char detail[96];
    snprintf(detail, sizeof(detail), "cam=%s", cam);
    return fail_with(err, ST_NOT_FOUND, detail);
}

static bool duplicate(Err *err, const char *cam)
{
    char detail[96];
    snprintf(detail, sizeof(detail), "cam=%s", cam);
    return fail_with(err, ST_DUP, detail);
}

static bool store(Journal *journal, const Entry *entry, Err *err)
{
    if (!jrn_record(journal, entry)) {
        return fail_with(err, ST_RANGE, "journal=full");
    }
    return true;
}

void ops_apply(Registry *registry, const Entry *entry)
{
    Feed *feed;
    if (entry->op == JOP_REGISTER) {
        Feed fresh;
        if (reg_find(registry, entry->cam) != NULL) {
            return;
        }
        memset(&fresh, 0, sizeof(fresh));
        snprintf(fresh.id, sizeof(fresh.id), "%s", entry->cam);
        snprintf(fresh.zone, sizeof(fresh.zone), "%s", entry->zone);
        fresh.fps = entry->fps;
        fresh.conf = entry->conf;
        reg_insert(registry, &fresh);
        return;
    }
    feed = reg_find(registry, entry->cam);
    if (feed == NULL) {
        return;
    }
    if (entry->op == JOP_UPDATE) {
        snprintf(feed->zone, sizeof(feed->zone), "%s", entry->zone);
        feed->fps = entry->fps;
        feed->conf = entry->conf;
    } else if (entry->op == JOP_REMOVE) {
        reg_drop(registry, entry->cam);
    } else if (entry->op == JOP_INGEST) {
        Agg *aggregate;
        if (!dom_accepts(feed, entry->obs)) {
            feed->rejected += 1;
            return;
        }
        aggregate = dom_aggregate(feed, entry->cls);
        aggregate->count += entry->count;
        aggregate->dwell += entry->dwell;
        aggregate->motion += entry->motion;
        feed->count += entry->count;
        feed->dwell += entry->dwell;
        feed->motion += entry->motion;
        feed->windows += 1;
        if (entry->count >= COUNT_SPIKE) {
            feed->alerts += 1;
        }
        if (entry->dwell >= DWELL_LONG) {
            feed->alerts += 1;
        }
    }
}

bool ops_register(Registry *registry, Journal *journal, const Lexed *lexed,
                  Lines *out, Err *err)
{
    static const char *const keys[] = {"cam", "zone", "fps", "conf"};
    const char *cam_raw;
    const char *zone_raw;
    const char *fps_raw;
    const char *conf_raw;
    Feed feed;
    Entry entry;
    if (!lex_check_keys(lexed, keys, 4, err)) {
        return false;
    }
    if (!lex_take(lexed, "cam", &cam_raw, err) ||
        !lex_take(lexed, "zone", &zone_raw, err) ||
        !lex_take(lexed, "fps", &fps_raw, err) ||
        !lex_take(lexed, "conf", &conf_raw, err)) {
        return false;
    }
    if (!dom_build_feed(cam_raw, zone_raw, fps_raw, conf_raw, &feed, err)) {
        return false;
    }
    if (!reg_insert(registry, &feed)) {
        return duplicate(err, feed.id);
    }
    memset(&entry, 0, sizeof(entry));
    entry.op = JOP_REGISTER;
    snprintf(entry.cam, sizeof(entry.cam), "%s", feed.id);
    snprintf(entry.zone, sizeof(entry.zone), "%s", feed.zone);
    entry.fps = feed.fps;
    entry.conf = feed.conf;
    if (!store(journal, &entry, err)) {
        return false;
    }
    lines_addf(out, "OK REGISTER cam=%s zone=%s fps=%lld conf=%lld",
               feed.id, feed.zone, (long long)feed.fps, (long long)feed.conf);
    return true;
}

bool ops_update(Registry *registry, Journal *journal, const Lexed *lexed,
                Lines *out, Err *err)
{
    static const char *const keys[] = {"cam", "key", "value"};
    const char *cam_raw;
    const char *key;
    const char *raw;
    Feed *feed;
    Entry entry;
    char cam[MAX_ID];
    if (!lex_check_keys(lexed, keys, 3, err)) {
        return false;
    }
    if (!lex_take(lexed, "cam", &cam_raw, err)) {
        return false;
    }
    if (!lex_label(cam_raw, "cam", cam, sizeof(cam), err)) {
        return false;
    }
    feed = reg_find(registry, cam);
    if (feed == NULL) {
        return no_id(err, cam);
    }
    if (!lex_take(lexed, "key", &key, err) || !lex_take(lexed, "value", &raw, err)) {
        return false;
    }
    if (strcmp(key, "zone") == 0) {
        if (!lex_label(raw, "zone", feed->zone, sizeof(feed->zone), err)) {
            return false;
        }
    } else if (strcmp(key, "fps") == 0) {
        if (!lex_int(raw, FPS_MIN, FPS_MAX, "fps", &feed->fps, err)) {
            return false;
        }
    } else if (strcmp(key, "conf") == 0) {
        if (!lex_int(raw, 0, CONF_MAX, "conf", &feed->conf, err)) {
            return false;
        }
    } else {
        return bad_field(err, "key");
    }
    memset(&entry, 0, sizeof(entry));
    entry.op = JOP_UPDATE;
    snprintf(entry.cam, sizeof(entry.cam), "%s", feed->id);
    snprintf(entry.zone, sizeof(entry.zone), "%s", feed->zone);
    entry.fps = feed->fps;
    entry.conf = feed->conf;
    if (!store(journal, &entry, err)) {
        return false;
    }
    lines_addf(out, "OK UPDATE cam=%s key=%s value=%s", feed->id, key, raw);
    return true;
}

bool ops_ingest(Registry *registry, Journal *journal, const Lexed *lexed,
                Lines *out, Err *err)
{
    static const char *const keys[] = {"cam", "cls", "conf", "count", "dwell", "motion"};
    const char *cam_raw;
    const char *cls_raw;
    const char *conf_raw;
    const char *count_raw;
    const char *dwell_raw;
    const char *motion_raw;
    Feed *feed;
    Window window;
    Entry entry;
    char cam[MAX_ID];
    if (!lex_check_keys(lexed, keys, 6, err)) {
        return false;
    }
    if (!lex_take(lexed, "cam", &cam_raw, err)) {
        return false;
    }
    if (!lex_label(cam_raw, "cam", cam, sizeof(cam), err)) {
        return false;
    }
    feed = reg_find(registry, cam);
    if (feed == NULL) {
        return no_id(err, cam);
    }
    if (!lex_take(lexed, "cls", &cls_raw, err) ||
        !lex_take(lexed, "conf", &conf_raw, err) ||
        !lex_take(lexed, "count", &count_raw, err) ||
        !lex_take(lexed, "dwell", &dwell_raw, err) ||
        !lex_take(lexed, "motion", &motion_raw, err)) {
        return false;
    }
    if (!dom_window(cls_raw, conf_raw, count_raw, dwell_raw, motion_raw, &window, err)) {
        return false;
    }
    memset(&entry, 0, sizeof(entry));
    entry.op = JOP_INGEST;
    snprintf(entry.cam, sizeof(entry.cam), "%s", feed->id);
    snprintf(entry.cls, sizeof(entry.cls), "%s", window.cls);
    entry.obs = window.conf;
    entry.count = window.count;
    entry.dwell = window.dwell;
    entry.motion = window.motion;
    if (!store(journal, &entry, err)) {
        return false;
    }
    if (!dom_accepts(feed, window.conf)) {
        feed->rejected += 1;
        lines_addf(out, "OK INGEST cam=%s cls=%s status=rejected rejected=%lld",
                   feed->id, window.cls, (long long)feed->rejected);
        return true;
    }
    {
        Agg *aggregate = dom_aggregate(feed, window.cls);
        aggregate->count += window.count;
        aggregate->dwell += window.dwell;
        aggregate->motion += window.motion;
        feed->count += window.count;
        feed->dwell += window.dwell;
        feed->motion += window.motion;
        feed->windows += 1;
        lines_addf(out, "OK INGEST cam=%s cls=%s status=accepted windows=%lld count=%lld",
                   feed->id, window.cls, (long long)feed->windows,
                   (long long)aggregate->count);
    }
    if (window.count >= COUNT_SPIKE) {
        feed->alerts += 1;
        lines_addf(out, "ALERT cam=%s code=COUNT_SPIKE value=%lld",
                   feed->id, (long long)window.count);
    }
    if (window.dwell >= DWELL_LONG) {
        feed->alerts += 1;
        lines_addf(out, "ALERT cam=%s code=DWELL_LONG value=%lld",
                   feed->id, (long long)window.dwell);
    }
    return true;
}

bool ops_remove(Registry *registry, Journal *journal, const Lexed *lexed,
                Lines *out, Err *err)
{
    static const char *const keys[] = {"cam"};
    const char *cam_raw;
    Feed *feed;
    Entry entry;
    char cam[MAX_ID];
    if (!lex_check_keys(lexed, keys, 1, err)) {
        return false;
    }
    if (!lex_take(lexed, "cam", &cam_raw, err)) {
        return false;
    }
    if (!lex_label(cam_raw, "cam", cam, sizeof(cam), err)) {
        return false;
    }
    feed = reg_find(registry, cam);
    if (feed == NULL) {
        return no_id(err, cam);
    }
    lines_addf(out, "OK REMOVE cam=%s windows=%lld count=%lld",
               feed->id, (long long)feed->windows, (long long)feed->count);
    reg_drop(registry, cam);
    memset(&entry, 0, sizeof(entry));
    entry.op = JOP_REMOVE;
    snprintf(entry.cam, sizeof(entry.cam), "%s", cam);
    if (!store(journal, &entry, err)) {
        return false;
    }
    return true;
}

bool ops_rollback(Registry *registry, Journal *journal, const Lexed *lexed,
                  Lines *out, Err *err)
{
    static const char *const keys[] = {"n"};
    const char *n_raw;
    int64_t n;
    int64_t available;
    int64_t applied;
    char detail[96];
    if (!lex_check_keys(lexed, keys, 1, err)) {
        return false;
    }
    if (!lex_take(lexed, "n", &n_raw, err)) {
        return false;
    }
    if (!lex_int(n_raw, 1, 1000, "n", &n, err)) {
        return false;
    }
    available = jrn_available(journal);
    if (n > available) {
        snprintf(detail, sizeof(detail), "n=%lld available=%lld",
                 (long long)n, (long long)available);
        return fail_with(err, ST_RANGE, detail);
    }
    jrn_drop_last(journal, n);
    applied = jrn_replay(journal, registry);
    lines_addf(out, "OK ROLLBACK n=%lld feeds=%d records=%lld",
               (long long)n, reg_size(registry), (long long)applied);
    return true;
}
