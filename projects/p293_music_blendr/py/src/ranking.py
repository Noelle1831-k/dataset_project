"""Deterministic multi-key ranking and score arithmetic."""

from parser import parse_int

RANK_MIN = 1
RANK_MAX = 200


def score_of(track):
    """Exact integer score: loudness * duration, tempo and pitch presence."""
    energy = (track.gain * track.dur) // 10000
    tempo = track.bpm * 2
    pitch = track.pitch
    if pitch < 0:
        pitch = -pitch
    return energy + tempo + pitch * 3


def parse_k(args):
    if len(args) != 1:
        return (False, 0)
    k = parse_int(args[0])
    if k is None:
        return (False, 0)
    if k < RANK_MIN or k > RANK_MAX:
        return (False, 0)
    return (True, k)


def compare(left, right):
    """Primary score descending, secondary id ascending."""
    if left[1] != right[1]:
        return -1 if left[1] > right[1] else 1
    if left[0] < right[0]:
        return -1
    if left[0] > right[0]:
        return 1
    return 0


def ordered(store):
    entries = []
    for track_id in store.ids():
        track = store.get(track_id)
        if track is None:
            continue
        entries.append((track.id, score_of(track)))
    for i in range(1, len(entries)):
        key = entries[i]
        j = i - 1
        while j >= 0 and compare(entries[j], key) > 0:
            entries[j + 1] = entries[j]
            j -= 1
        entries[j + 1] = key
    return entries


def top_k(store, k):
    entries = ordered(store)
    limit = k
    if limit > len(entries):
        limit = len(entries)
    return entries[:limit]


def render_rank(entries):
    lines = ["RANK %d" % (len(entries),)]
    for entry in entries:
        lines.append("%s %d" % (entry[0], entry[1]))
    return lines
