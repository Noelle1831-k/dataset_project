"""Deterministic multi-key ranking and top-K extraction."""
from parser import isqrt


def track_energy(track):
    energy = 0
    for value in track["samples"]:
        energy += value * value
    return energy


def track_peak(track):
    peak = 0
    for value in track["samples"]:
        magnitude = value if value >= 0 else -value
        if magnitude > peak:
            peak = magnitude
    return peak


def rank_key(track):
    """Energy descending, then peak descending, then id ascending."""
    return (-track_energy(track), -track_peak(track), track["id"])


def ranked(store):
    return sorted(store["tracks"].values(), key=rank_key)


def top_k(store, k):
    """Return (rank, track) pairs for the strongest min(k, n) tracks."""
    ordered = ranked(store)
    limit = k if k < len(ordered) else len(ordered)
    result = []
    for index in range(limit):
        result.append((index + 1, ordered[index]))
    return result


def best_track(store):
    ordered = ranked(store)
    if not ordered:
        return None
    return ordered[0]


def track_summary(track):
    """Energy, peak and integer RMS shared by the TOP report."""
    energy = track_energy(track)
    peak = track_peak(track)
    count = len(track["samples"])
    rms = isqrt(energy // count) if count > 0 else 0
    return energy, peak, rms
