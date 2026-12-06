

def new_store():
    return {"items": {}, "seq": 0}


def make_item(aid, topic, cat, score, sent, views, seq):
    return {
        "id": aid,
        "topic": topic,
        "cat": cat,
        "score": score,
        "sent": sent,
        "views": views,
        "seq": seq,
    }


def copy_item(item):
    if item is None:
        return None
    return {
        "id": item["id"],
        "topic": item["topic"],
        "cat": item["cat"],
        "score": item["score"],
        "sent": item["sent"],
        "views": item["views"],
        "seq": item["seq"],
    }


def store_get(store, aid):
    return store["items"].get(aid)


def store_has(store, aid):
    return aid in store["items"]


def store_put(store, item):
    store["seq"] = store["seq"] + 1
    item["seq"] = store["seq"]
    store["items"][item["id"]] = item
    return item


def store_remove(store, aid):
    if aid not in store["items"]:
        return None
    removed = store["items"].pop(aid)
    return removed


def store_restore(store, item):
    if item is None:
        return None
    restored = copy_item(item)
    store["items"][restored["id"]] = restored
    return restored


def all_items(store):
    out = []
    for key in store["items"]:
        out.append(store["items"][key])
    return out


def store_size(store):
    return len(store["items"])


def total_views(store):
    acc = 0
    for item in all_items(store):
        acc = acc + item["views"]
    return acc
