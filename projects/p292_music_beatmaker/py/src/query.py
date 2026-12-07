from store import all_hits


def matches_sound(hit, sound):
    return sound == "*" or hit["sound"] == sound


def in_range(hit, low, high):
    return hit["step"] >= low and hit["step"] <= high


def filter_hits(state, sound):
    filtered = []
    for hit in all_hits(state):
        if matches_sound(hit, sound):
            filtered.append(dict(hit))
    return filtered


def query_hits(state, sound, low, high):
    selected = []
    for hit in all_hits(state):
        if not matches_sound(hit, sound):
            continue
        if not in_range(hit, low, high):
            continue
        selected.append(dict(hit))
    selected.sort(key=lambda hit: (hit["step"], -hit["vel"], hit["id"]))
    return selected


def count_steps(state, sound, low, high):
    count = 0
    for hit in filter_hits(state, sound):
        if in_range(hit, low, high):
            count += 1
    return count


def query_by_sound(state, sound):
    return query_hits(state, sound, 0, 63)
