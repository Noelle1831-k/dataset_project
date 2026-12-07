"""Filtering, tag matches, and deterministic catalog scans."""

from parser import tag_csv


def matches(item, lang, tag, low, high):
    if item.size < low or item.size > high:
        return False
    if lang != "*" and item.lang != lang:
        return False
    if tag != "*" and tag not in item.tags:
        return False
    return True


def search_items(store, lang, tag, low, high):
    found = []
    for item in store.all():
        if matches(item, lang, tag, low, high):
            found.append(item)
    found.sort(key=lambda item: (item.size, item.sid))
    return found


def format_search(rows):
    lines = ["RESULT {}".format(len(rows))]
    for item in rows:
        lines.append("SNIP {} {} {} {} {} {}".format(
            item.sid, item.lang, item.size, item.score, item.uses,
            tag_csv(item.tags)))
    return lines


def find_by_language(store, lang):
    rows = []
    for item in store.all():
        if item.lang == lang:
            rows.append(item)
    rows.sort(key=lambda item: item.sid)
    return rows
