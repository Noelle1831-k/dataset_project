"""Filtering, range scans and deterministic frame listings."""

from parser import is_lower_ident, fail


def matches(frame, category, min_rating, tag):
    """Compound predicate: category wildcard, rating floor and tag membership."""
    if category != "*" and frame.category != category:
        return False
    if frame.rating < min_rating:
        return False
    if tag != "-" and not frame.has_tag(tag):
        return False
    return True


def sort_key(frame):
    return (-frame.rating, frame.fid)


def search(store, category, min_rating, tag):
    if category != "*" and not is_lower_ident(category):
        return fail("SYNTAX"), []
    if tag != "-" and not is_lower_ident(tag):
        return fail("SYNTAX"), []
    hits = []
    for frame in store.all_frames():
        if matches(frame, category, min_rating, tag):
            hits.append(frame)
    hits.sort(key=sort_key)
    lines = []
    for frame in hits:
        lines.append("FRAME " + frame.fid + " " + frame.name + " " + frame.category + " " + str(frame.rating))
    return "FOUND " + str(len(hits)), lines


def by_category(store, category):
    if not is_lower_ident(category):
        return fail("SYNTAX"), []
    hits = []
    for frame in store.all_frames():
        if frame.category == category:
            hits.append(frame)
    hits.sort(key=sort_key)
    lines = []
    for frame in hits:
        lines.append("CAT " + category + " " + frame.fid + " " + str(frame.rating))
    return "CATLIST " + str(len(hits)), lines


def tag_scan(store, tag):
    """Count frames carrying a tag and report their ids ascending."""
    if not is_lower_ident(tag):
        return fail("SYNTAX"), []
    ids = []
    for frame in store.all_frames():
        if frame.has_tag(tag):
            ids.append(frame.fid)
    ids.sort()
    lines = []
    for fid in ids:
        lines.append("TAGGED " + tag + " " + fid)
    return "TAGSCAN " + str(len(ids)), lines


def photo_lookup(store, photo):
    if not is_lower_ident(photo):
        return fail("SYNTAX")
    if photo in store.photos:
        return "PHOTO " + photo + " " + store.photos[photo]
    return fail("NO_PHOTO")
