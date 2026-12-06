#include "app.hpp"

static Frame make_frame(const std::string &kind, const std::string &aid, Item *before) {
    Frame frame;
    frame.kind = kind;
    frame.id = aid;
    if (before != nullptr) {
        frame.before = *before;
        frame.has_before = true;
    }
    return frame;
}

std::string do_add(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return "ERR ARGS";
    }
    const std::string &aid = args[0];
    const std::string &topic = args[1];
    const std::string &cat = args[2];
    if (!valid_id(aid)) {
        return "ERR ID";
    }
    if (!valid_topic(topic)) {
        return "ERR ARGS";
    }
    if (!valid_category(cat)) {
        return "ERR CAT";
    }
    long long score = 0;
    IntCheck check = classify_int(args[3], 0, SCORE_MAX, &score);
    if (check == IntCheck::Bad) {
        return "ERR ARGS";
    }
    if (check == IntCheck::Range) {
        return "ERR RANGE";
    }
    long long sent = 0;
    check = classify_int(args[4], -SENT_ABS_MAX, SENT_ABS_MAX, &sent);
    if (check == IntCheck::Bad) {
        return "ERR ARGS";
    }
    if (check == IntCheck::Range) {
        return "ERR RANGE";
    }
    if (store_has(store, aid)) {
        return "ERR EXISTS";
    }
    Item item = make_item(aid, topic, cat, score, sent, 0);
    hist_push(hist, make_frame("ADD", aid, nullptr));
    Item *saved = store_put(store, item);
    return "OK ADD " + aid + " " + std::to_string(trend_of(saved));
}

std::string do_update(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARGS";
    }
    const std::string &aid = args[0];
    long long score = 0;
    IntCheck check = classify_int(args[1], 0, SCORE_MAX, &score);
    if (check == IntCheck::Bad) {
        return "ERR ARGS";
    }
    if (check == IntCheck::Range) {
        return "ERR RANGE";
    }
    long long sent = 0;
    check = classify_int(args[2], -SENT_ABS_MAX, SENT_ABS_MAX, &sent);
    if (check == IntCheck::Bad) {
        return "ERR ARGS";
    }
    if (check == IntCheck::Range) {
        return "ERR RANGE";
    }
    Item *item = store_get(store, aid);
    if (item == nullptr) {
        return "ERR NOTFOUND";
    }
    hist_push(hist, make_frame("UPD", aid, item));
    item->score = score;
    item->sent = sent;
    return "OK UPD " + aid + " " + std::to_string(trend_of(item));
}

std::string do_view(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    const std::string &aid = args[0];
    long long delta = 0;
    IntCheck check = classify_int(args[1], 0, VIEW_DELTA_MAX, &delta);
    if (check == IntCheck::Bad) {
        return "ERR ARGS";
    }
    if (check == IntCheck::Range) {
        return "ERR RANGE";
    }
    Item *item = store_get(store, aid);
    if (item == nullptr) {
        return "ERR NOTFOUND";
    }
    if (item->views + delta > VIEWS_MAX) {
        return "ERR RANGE";
    }
    hist_push(hist, make_frame("VIEW", aid, item));
    item->views = item->views + delta;
    return "OK VIEW " + aid + " " + std::to_string(item->views);
}

std::string do_delete(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    const std::string &aid = args[0];
    if (!valid_id(aid)) {
        return "ERR ID";
    }
    Item *item = store_get(store, aid);
    if (item == nullptr) {
        return "ERR NOTFOUND";
    }
    hist_push(hist, make_frame("DEL", aid, item));
    store_remove(store, aid);
    return "OK DEL " + aid;
}
