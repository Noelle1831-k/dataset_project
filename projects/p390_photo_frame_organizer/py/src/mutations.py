"""State transitions for frames, categories, tags, updates and applications."""

from parser import is_lower_ident, parse_ranged, fail
from store import Frame, Category


def add_frame(store, history, fid, name, category, width, height, rating):
    if not is_lower_ident(fid) or not is_lower_ident(name):
        return fail("SYNTAX")
    if not is_lower_ident(category):
        return fail("SYNTAX")
    if store.get_frame(fid) is not None:
        return fail("DUP_ID")
    cat = store.get_category(category)
    if cat is None:
        return fail("NO_CAT")
    frame = Frame(fid, name, category, width, height, rating)
    if not store.put_frame(frame):
        return fail("CAPACITY")
    history.record("FRAME", fid, "-", 0)
    return "OK FRAME " + fid


def add_category(store, history, name, theme):
    if not is_lower_ident(name) or not is_lower_ident(theme):
        return fail("SYNTAX")
    if store.get_category(name) is not None:
        return fail("DUP_CAT")
    category = Category(name, theme)
    if not store.put_category(category):
        return fail("CAPACITY")
    history.record("CATEGORY", name, theme, 0)
    return "OK CATEGORY " + name


def add_tag(store, history, fid, tag):
    if not is_lower_ident(fid) or not is_lower_ident(tag):
        return fail("SYNTAX")
    frame = store.get_frame(fid)
    if frame is None:
        return fail("NO_FRAME")
    if frame.has_tag(tag):
        return "TAG EXISTS " + fid + " " + tag
    frame.add_tag(tag)
    store.tags_total += 1
    history.record("TAG", fid, tag, 0)
    return "TAG " + fid + " " + tag


def update_rating(store, history, fid, rating):
    if not is_lower_ident(fid):
        return fail("SYNTAX")
    frame = store.get_frame(fid)
    if frame is None:
        return fail("NO_FRAME")
    old = frame.rating
    frame.rating = rating
    history.record("UPDATE", fid, str(old), rating)
    return "UPDATED " + fid + " " + str(rating)


def delete_frame(store, history, fid):
    if not is_lower_ident(fid):
        return fail("SYNTAX")
    frame = store.remove_frame(fid)
    if frame is None:
        return fail("NO_FRAME")
    removed = []
    for tag in frame.tags:
        removed.append(tag)
    entry = history.record("DELETE", fid, str(frame.rating), len(removed))
    history.attach(entry, frame)
    return "DELETED " + fid


def apply_frame(store, history, photo, fid):
    if not is_lower_ident(photo) or not is_lower_ident(fid):
        return fail("SYNTAX")
    frame = store.get_frame(fid)
    if frame is None:
        return fail("NO_FRAME")
    previous = None
    if photo in store.photos:
        previous = store.photos[photo]
    store.photos[photo] = fid
    store.applied += 1
    entry = history.record("APPLY", photo, fid, 0)
    history.attach(entry, previous)
    return "APPLIED " + photo + " " + fid


def undo_last(store, history):
    entry = history.pop()
    if entry is None:
        return fail("NO_HISTORY")
    kind = entry["kind"]
    a = entry["a"]
    if kind == "FRAME":
        store.remove_frame(a)
    elif kind == "CATEGORY":
        store.remove_category(a)
    elif kind == "TAG":
        frame = store.get_frame(a)
        if frame is not None and frame.drop_tag(entry["b"]):
            store.tags_total -= 1
    elif kind == "UPDATE":
        frame = store.get_frame(a)
        if frame is not None:
            frame.rating = int(entry["b"])
    elif kind == "DELETE":
        snapshot = entry.get("snapshot")
        if snapshot is not None and store.get_frame(snapshot.fid) is None:
            store.put_frame(snapshot)
            store.tags_total += len(snapshot.tags)
    elif kind == "APPLY":
        photo = a
        previous = entry.get("snapshot")
        if store.applied > 0:
            store.applied -= 1
        if previous is None:
            if photo in store.photos:
                del store.photos[photo]
        else:
            store.photos[photo] = previous
    else:
        return fail("NO_HISTORY")
    return "UNDO OK " + kind
