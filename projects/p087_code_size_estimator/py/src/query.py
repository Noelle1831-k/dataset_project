"""Filtering predicates and ordered record scans."""


def matches(entry, lang, kind):
    if lang != "*" and entry["lang"] != lang:
        return False
    if kind != "*" and entry["kind"] != kind:
        return False
    return True


def filter_entries(store, lang, kind):
    result = []
    for entry in store.all_entries():
        if matches(entry, lang, kind):
            result.append(entry)
    return result


def list_ids(store, lang, kind):
    ids = []
    for entry in filter_entries(store, lang, kind):
        ids.append(entry["id"])
    return ids


def count_matches(entries):
    seen = {}
    for entry in entries:
        key = entry["lang"] + ":" + entry["kind"]
        seen[key] = seen.get(key, 0) + 1
    return seen
