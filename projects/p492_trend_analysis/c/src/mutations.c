#include "app.h"

static Frame make_frame(int kind, const Item *before, const char *aid) {
    Frame frame;
    memset(&frame, 0, sizeof(frame));
    frame.kind = kind;
    snprintf(frame.id, sizeof(frame.id), "%s", aid);
    if (before != NULL) {
        frame.before = *before;
        frame.has_before = 1;
    }
    return frame;
}

char *do_add(Store *store, History *hist, char **args, size_t nargs) {
    if (nargs != 5) {
        return text_dup("ERR ARGS");
    }
    const char *aid = args[0];
    const char *topic = args[1];
    const char *cat = args[2];
    if (!valid_id(aid)) {
        return text_dup("ERR ID");
    }
    if (!valid_topic(topic)) {
        return text_dup("ERR ARGS");
    }
    if (!valid_category(cat)) {
        return text_dup("ERR CAT");
    }
    long long score = 0;
    enum IntStatus status = classify_int(args[3], 0, SCORE_MAX, &score);
    if (status == INT_BAD) {
        return text_dup("ERR ARGS");
    }
    if (status == INT_RANGE) {
        return text_dup("ERR RANGE");
    }
    long long sent = 0;
    status = classify_int(args[4], -SENT_ABS_MAX, SENT_ABS_MAX, &sent);
    if (status == INT_BAD) {
        return text_dup("ERR ARGS");
    }
    if (status == INT_RANGE) {
        return text_dup("ERR RANGE");
    }
    if (store_has(store, aid)) {
        return text_dup("ERR EXISTS");
    }
    Item item;
    memset(&item, 0, sizeof(item));
    snprintf(item.id, sizeof(item.id), "%s", aid);
    snprintf(item.topic, sizeof(item.topic), "%s", topic);
    snprintf(item.cat, sizeof(item.cat), "%s", cat);
    item.score = score;
    item.sent = sent;
    item.views = 0;
    Frame frame = make_frame(FRAME_ADD, NULL, aid);
    hist_push(hist, &frame);
    Item *saved = store_add(store, &item);
    if (saved == NULL) {
        return text_dup("ERR ARGS");
    }
    return fmt_alloc("OK ADD %s %lld", aid, trend_of(saved));
}

char *do_update(Store *store, History *hist, char **args, size_t nargs) {
    if (nargs != 3) {
        return text_dup("ERR ARGS");
    }
    const char *aid = args[0];
    long long score = 0;
    enum IntStatus status = classify_int(args[1], 0, SCORE_MAX, &score);
    if (status == INT_BAD) {
        return text_dup("ERR ARGS");
    }
    if (status == INT_RANGE) {
        return text_dup("ERR RANGE");
    }
    long long sent = 0;
    status = classify_int(args[2], -SENT_ABS_MAX, SENT_ABS_MAX, &sent);
    if (status == INT_BAD) {
        return text_dup("ERR ARGS");
    }
    if (status == INT_RANGE) {
        return text_dup("ERR RANGE");
    }
    Item *item = store_get(store, aid);
    if (item == NULL) {
        return text_dup("ERR NOTFOUND");
    }
    Frame frame = make_frame(FRAME_UPD, item, aid);
    hist_push(hist, &frame);
    item->score = score;
    item->sent = sent;
    return fmt_alloc("OK UPD %s %lld", aid, trend_of(item));
}

char *do_view(Store *store, History *hist, char **args, size_t nargs) {
    if (nargs != 2) {
        return text_dup("ERR ARGS");
    }
    const char *aid = args[0];
    long long delta = 0;
    enum IntStatus status = classify_int(args[1], 0, VIEW_DELTA_MAX, &delta);
    if (status == INT_BAD) {
        return text_dup("ERR ARGS");
    }
    if (status == INT_RANGE) {
        return text_dup("ERR RANGE");
    }
    Item *item = store_get(store, aid);
    if (item == NULL) {
        return text_dup("ERR NOTFOUND");
    }
    if (item->views + delta > VIEWS_MAX) {
        return text_dup("ERR RANGE");
    }
    Frame frame = make_frame(FRAME_VIEW, item, aid);
    hist_push(hist, &frame);
    item->views = item->views + delta;
    return fmt_alloc("OK VIEW %s %lld", aid, item->views);
}

char *do_delete(Store *store, History *hist, char **args, size_t nargs) {
    if (nargs != 1) {
        return text_dup("ERR ARGS");
    }
    const char *aid = args[0];
    if (!valid_id(aid)) {
        return text_dup("ERR ID");
    }
    Item *item = store_get(store, aid);
    if (item == NULL) {
        return text_dup("ERR NOTFOUND");
    }
    Frame frame = make_frame(FRAME_DEL, item, aid);
    hist_push(hist, &frame);
    store_remove(store, aid);
    return fmt_alloc("OK DEL %s", aid);
}
