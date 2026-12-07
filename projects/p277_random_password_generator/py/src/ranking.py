"""Deterministic capacity ranking for password profiles."""

from store import pool_size


def floor_log2(value):
    """Integer floor of log base two using repeated shifting."""
    bits = 0
    while value > 1:
        value >>= 1
        bits += 1
    return bits


def capacity(profile):
    """Approximate integer bits available for a generated password."""
    size = pool_size(profile.classes, profile.noambig)
    bits = floor_log2(size)
    return profile.length * bits + bits


def ranked(store, limit):
    """Return at most limit profiles by descending capacity, then name."""
    entries = []
    for profile in store.profiles:
        entries.append(profile)
    entries.sort(key=lambda item: (-capacity(item), item.name))
    result = []
    for profile in entries:
        if len(result) >= limit:
            break
        result.append(profile)
    return result
