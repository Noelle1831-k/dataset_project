"""In-memory catalog storage and entry copies."""

MAX_ENTRIES = 1000


def new_store():
    return {"items": {}, "order": 0}


def make_entry(item_id, title, region, kind, quality, popularity, visits):
    return {
        "id": item_id,
        "title": title,
        "region": region,
        "kind": kind,
        "quality": quality,
        "popularity": popularity,
        "visits": visits,
    }


def copy_entry(entry):
    if entry is None:
        return None
    copy = {}
    for key in ("id", "title", "region", "kind", "quality",
                "popularity", "visits"):
        copy[key] = entry[key]
    return copy


def store_get(store, item_id):
    return store["items"].get(item_id)


def store_exists(store, item_id):
    return item_id in store["items"]


def store_count(store):
    return len(store["items"])


def store_full(store):
    return len(store["items"]) >= MAX_ENTRIES


def store_insert(store, entry):
    if store_full(store):
        return False
    store["items"][entry["id"]] = copy_entry(entry)
    store["order"] += 1
    return True


def store_remove(store, item_id):
    if item_id not in store["items"]:
        return None
    removed = store["items"].pop(item_id)
    store["order"] += 1
    return removed


def all_entries(store):
    result = []
    for key in sorted(store["items"].keys()):
        result.append(store["items"][key])
    return result


def distinct_regions(entries):
    seen = set()
    for entry in entries:
        seen.add(entry["region"])
    return len(seen)
