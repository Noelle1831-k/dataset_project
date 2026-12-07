"""State transitions for create, update, use, and delete operations."""

from store import Snippet


def _record(history, store, action):
    history.record(store, action)


def add_item(store, history, sid, lang, size, score, tags):
    if store.find(sid) is not None:
        return ["ERR EXISTS"]
    _record(history, store, "ADD")
    store.insert(Snippet(sid, lang, size, score, 0, tags))
    return ["OK ADD {} {}".format(sid, store.count())]


def modify_item(store, history, sid, size, score, tags):
    item = store.find(sid)
    if item is None:
        return ["ERR NOT_FOUND"]
    _record(history, store, "MOD")
    item.size = size
    item.score = score
    item.tags = tags
    return ["OK MOD {}".format(sid)]


def use_item(store, history, sid):
    item = store.find(sid)
    if item is None:
        return ["ERR NOT_FOUND"]
    _record(history, store, "USE")
    item.uses += 1
    return ["OK USE {} {}".format(sid, item.uses)]


def drop_item(store, history, sid):
    if store.find(sid) is None:
        return ["ERR NOT_FOUND"]
    _record(history, store, "DROP")
    store.remove(sid)
    return ["OK DROP {} {}".format(sid, store.count())]
