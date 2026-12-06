"""Filtering, ordering, and display for discovery listings."""

from store import all_entries


def matches(entry, region, kind, min_quality):
    if region != "*" and entry["region"] != region:
        return False
    if kind != "*" and entry["kind"] != kind:
        return False
    return entry["quality"] >= min_quality


def compare_for_list(left, right):
    if left["quality"] != right["quality"]:
        return -1 if left["quality"] > right["quality"] else 1
    if left["popularity"] != right["popularity"]:
        return -1 if left["popularity"] > right["popularity"] else 1
    if left["visits"] != right["visits"]:
        return -1 if left["visits"] > right["visits"] else 1
    if left["id"] < right["id"]:
        return -1
    if left["id"] > right["id"]:
        return 1
    return 0


def select_entries(store, region, kind, min_quality, limit):
    chosen = []
    for entry in all_entries(store):
        if matches(entry, region, kind, min_quality):
            chosen.append(entry)
    chosen.sort(key=lambda e: (
        -e["quality"], -e["popularity"], -e["visits"], e["id"]
    ))
    if limit < len(chosen):
        return chosen[:limit]
    return chosen


def score_entry(entry):
    return entry["quality"] * 100 + entry["popularity"]


def listing_row(entry):
    return "{} {} {} {} {} {} {} {}".format(
        entry["id"], entry["title"], entry["region"], entry["kind"],
        entry["quality"], entry["popularity"], entry["visits"],
        score_entry(entry)
    )
