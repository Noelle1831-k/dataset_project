"""Create, update, delete and preference transitions with history capture."""

from history import (
    KIND_ADD,
    KIND_BOOK,
    KIND_DEL,
    KIND_DROP,
    KIND_PREF,
    KIND_UPDATE,
    Record,
)
from ranking import relevance
from store import Article


def _fail(code):
    return "ERR " + code


def add_article(store, hist, aid, topic, source, score, words, bookmarked):
    if store.has(aid):
        return _fail("DUP")
    art = Article(aid, topic, source, score, words, bookmarked)
    store.insert(art)
    hist.push(Record(KIND_ADD, {"aid": aid}))
    return "OK ADDED " + aid


def update_article(store, hist, aid, score, words):
    art = store.get(aid)
    if art is None:
        return _fail("NOENT")
    hist.push(Record(KIND_UPDATE, {"aid": aid, "score": art.score, "words": art.words}))
    art.score = score
    art.words = words
    return "OK UPDATE " + aid + " " + str(relevance(store, art))


def delete_article(store, hist, aid):
    art = store.remove(aid)
    if art is None:
        return _fail("NOENT")
    hist.push(Record(KIND_DEL, {"article": art.clone()}))
    return "OK DEL " + aid


def set_bookmark(store, hist, aid, flag):
    art = store.get(aid)
    if art is None:
        return _fail("NOENT")
    old = art.bookmarked
    if old != flag:
        hist.push(Record(KIND_BOOK, {"aid": aid, "old": old}))
        art.bookmarked = flag
        if flag:
            store.bookmark_count += 1
        else:
            store.bookmark_count -= 1
    return "OK BOOK " + aid + " " + str(art.bookmarked)


def set_preference(store, hist, kind, key, weight):
    if kind == "T":
        old = store.set_topic_weight(key, weight)
        slot = "topic"
    else:
        old = store.set_source_weight(key, weight)
        slot = "source"
    hist.push(Record(KIND_PREF, {"kind": kind, "key": key, "old": old}))
    return "OK PREF " + key + " " + str(weight)


def drop_preference(store, hist, kind, key):
    if kind == "T":
        old = store.drop_topic_weight(key)
    else:
        old = store.drop_source_weight(key)
    if old is None:
        return _fail("NOENT")
    hist.push(Record(KIND_DROP, {"kind": kind, "key": key, "old": old}))
    return "OK DROP " + key


def _replay(store, record):
    kind = record.kind
    data = record.payload
    if kind == KIND_ADD:
        store.remove(data["aid"])
        return True
    if kind == KIND_DEL:
        store.insert(data["article"].clone())
        return True
    if kind == KIND_UPDATE:
        art = store.get(data["aid"])
        if art is None:
            return False
        art.score = data["score"]
        art.words = data["words"]
        return True
    if kind == KIND_BOOK:
        art = store.get(data["aid"])
        if art is None:
            return False
        if art.bookmarked != data["old"]:
            art.bookmarked = data["old"]
            if data["old"]:
                store.bookmark_count += 1
            else:
                store.bookmark_count -= 1
        return True
    if kind == KIND_PREF:
        if data["kind"] == "T":
            if data["old"] is None:
                store.drop_topic_weight(data["key"])
            else:
                store.set_topic_weight(data["key"], data["old"])
        else:
            if data["old"] is None:
                store.drop_source_weight(data["key"])
            else:
                store.set_source_weight(data["key"], data["old"])
        return True
    if kind == KIND_DROP:
        if data["kind"] == "T":
            store.set_topic_weight(data["key"], data["old"])
        else:
            store.set_source_weight(data["key"], data["old"])
        return True
    return False


def undo(store, hist, count):
    if not hist.can_undo():
        return _fail("EMPTY")
    taken = hist.take(count)
    applied = 0
    for record in taken:
        if _replay(store, record):
            applied += 1
    return "OK UNDO " + str(applied)
