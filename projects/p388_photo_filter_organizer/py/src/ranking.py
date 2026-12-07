"""Composite scoring and deterministic top-K ranking."""


def strength_component(item):
    return item["strength"] * 2


def tag_component(item):
    return len(item["tags"]) * 7


def preference_component(item):
    return item["favorite"] * 25


def filter_score(item):
    """Integer-only score: strength, tag richness, favorite, name length."""
    return (strength_component(item) + tag_component(item)
            + preference_component(item) + len(item["name"]))


def rank_filters(store, limit, category):
    """Sort by score descending then id ascending, and keep at most limit."""
    chosen = []
    for item in store:
        if category == "*" or item["category"] == category:
            chosen.append(item)
    chosen.sort(key=lambda item: (-filter_score(item), item["id"]))
    count = min(limit, len(chosen))
    lines = ["RANKED %d" % count]
    for idx in range(count):
        item = chosen[idx]
        lines.append("%d %d" % (item["id"], filter_score(item)))
    return lines
