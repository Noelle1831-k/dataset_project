"""Snippet container, identifier index and capacity bookkeeping."""

MAX_SNIPPETS = 64
MAX_DESC_LEN = 200


def make_store():
    return {"items": {}, "order": [], "seq": 0}


def make_item(sid, tag, lang, chars, score, desc):
    return {
        "id": sid,
        "tag": tag,
        "lang": lang,
        "chars": chars,
        "score": score,
        "desc": desc,
    }


def snippet_count(store):
    return len(store["order"])


def find_index(store, sid):
    order = store["order"]
    for i in range(len(order)):
        if order[i] == sid:
            return i
    return -1


def get_item(store, sid):
    return store["items"].get(sid)


def is_full(store):
    return len(store["order"]) >= MAX_SNIPPETS


def put_item(store, item):
    if item["id"] not in store["items"]:
        store["order"].append(item["id"])
    store["items"][item["id"]] = item
    store["seq"] += 1


def drop_item(store, sid):
    idx = find_index(store, sid)
    if idx < 0:
        return None
    item = store["items"].pop(sid)
    order = store["order"]
    for i in range(idx, len(order) - 1):
        order[i] = order[i + 1]
    order.pop()
    return item


def list_items(store, tag):
    out = []
    for sid in store["order"]:
        item = store["items"][sid]
        if tag == "*" or item["tag"] == tag:
            out.append(item)
    return out
