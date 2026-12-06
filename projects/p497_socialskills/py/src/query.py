"""Filtering and range scan helpers over the user table."""

from mutations import is_active


def filter_min(store, skill, minimum):
    """All users whose skill score reaches the threshold, uid ascending."""
    hits = []
    for user in store.users:
        if user.scores[skill] >= minimum:
            hits.append(user)
    hits.sort(key=lambda item: item.uid)
    return hits


def count_at_least(store, skill, minimum):
    """Count users at or above a threshold without materialising a list."""
    total = 0
    for user in store.users:
        if user.scores[skill] >= minimum:
            total += 1
    return total


def active_count(store, skill):
    """Count users whose score clears the readiness threshold."""
    total = 0
    for user in store.users:
        if is_active(user, skill):
            total += 1
    return total


def sorted_users(store):
    """Stable uid ordered view of the whole table."""
    view = list(store.users)
    view.sort(key=lambda item: item.uid)
    return view


def lookup_prefix(store, prefix):
    """Case sensitive uid prefix scan, used for deterministic spot checks."""
    hits = []
    for user in sorted_users(store):
        if len(prefix) <= len(user.uid) and user.uid[: len(prefix)] == prefix:
            hits.append(user)
    return hits
