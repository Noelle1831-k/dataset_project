from parser import SCORE_MAX, SENT_ABS_MAX
from parser import VIEWS_MAX, VIEW_DELTA_MAX, classify_int, valid_id, valid_topic, valid_category
from ranking import trend_of
from store import store_get, store_has, store_put, store_remove, make_item, copy_item


def frame_of(kind, aid, before):
    return {"kind": kind, "id": aid, "before": copy_item(before)}


def do_add(store, hist, args):
    if len(args) != 5:
        return "ERR ARGS"
    aid = args[0]
    topic = args[1]
    cat = args[2]
    if not valid_id(aid):
        return "ERR ID"
    if not valid_topic(topic):
        return "ERR ARGS"
    if not valid_category(cat):
        return "ERR CAT"
    status, score = classify_int(args[3], 0, SCORE_MAX)
    if status == "bad":
        return "ERR ARGS"
    if status == "range":
        return "ERR RANGE"
    sstatus, sent = classify_int(args[4], -SENT_ABS_MAX, SENT_ABS_MAX)
    if sstatus == "bad":
        return "ERR ARGS"
    if sstatus == "range":
        return "ERR RANGE"
    if store_has(store, aid):
        return "ERR EXISTS"
    item = make_item(aid, topic, cat, score, sent, 0, 0)
    hist.push(frame_of("ADD", aid, None))
    store_put(store, item)
    return "OK ADD " + aid + " " + str(trend_of(item))


def do_update(store, hist, args):
    if len(args) != 3:
        return "ERR ARGS"
    aid = args[0]
    status, score = classify_int(args[1], 0, SCORE_MAX)
    if status == "bad":
        return "ERR ARGS"
    if status == "range":
        return "ERR RANGE"
    sstatus, sent = classify_int(args[2], -SENT_ABS_MAX, SENT_ABS_MAX)
    if sstatus == "bad":
        return "ERR ARGS"
    if sstatus == "range":
        return "ERR RANGE"
    item = store_get(store, aid)
    if item is None:
        return "ERR NOTFOUND"
    hist.push(frame_of("UPD", aid, item))
    item["score"] = score
    item["sent"] = sent
    return "OK UPD " + aid + " " + str(trend_of(item))


def do_view(store, hist, args):
    if len(args) != 2:
        return "ERR ARGS"
    aid = args[0]
    vstatus, delta = classify_int(args[1], 0, VIEW_DELTA_MAX)
    if vstatus == "bad":
        return "ERR ARGS"
    if vstatus == "range":
        return "ERR RANGE"
    item = store_get(store, aid)
    if item is None:
        return "ERR NOTFOUND"
    if item["views"] + delta > VIEWS_MAX:
        return "ERR RANGE"
    hist.push(frame_of("VIEW", aid, item))
    item["views"] = item["views"] + delta
    return "OK VIEW " + aid + " " + str(item["views"])


def do_delete(store, hist, args):
    if len(args) != 1:
        return "ERR ARGS"
    aid = args[0]
    if not valid_id(aid):
        return "ERR ID"
    item = store_get(store, aid)
    if item is None:
        return "ERR NOTFOUND"
    hist.push(frame_of("DEL", aid, item))
    store_remove(store, aid)
    return "OK DEL " + aid
