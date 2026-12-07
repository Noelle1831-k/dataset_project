"""Predicate filtering, id-ordered scans, and wire formatting."""

from parser import join_tags
from ranking import filter_score


def matches(item, category, tag, low, high):
    if category != "*" and item["category"] != category:
        return False
    if tag != "*" and tag not in item["tags"]:
        return False
    return low <= item["strength"] <= high


def format_filter(item):
    return "FILTER %d %s %s %s %d %d %d" % (
        item["id"], item["name"], item["category"], join_tags(item["tags"]),
        item["strength"], item["favorite"], filter_score(item)
    )


def list_filters(store, category, tag, low, high):
    """Return matching records sorted by ascending id with a COUNT header."""
    chosen = []
    for item in store:
        if matches(item, category, tag, low, high):
            chosen.append(item)
    chosen.sort(key=lambda item: item["id"])
    lines = ["COUNT %d" % len(chosen)]
    for item in chosen:
        lines.append(format_filter(item))
    return lines


def get_filter(store, fid):
    for item in store:
        if item["id"] == fid:
            return format_filter(item)
    return None
