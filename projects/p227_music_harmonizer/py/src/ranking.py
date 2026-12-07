from functools import cmp_to_key

from query import track_line


def precedes(left, right):
    if left.score != right.score:
        return left.score > right.score
    if left.level != right.level:
        return left.level > right.level
    return left.id < right.id


def compare_tracks(left, right):
    if precedes(left, right):
        return -1
    if precedes(right, left):
        return 1
    return 0


def rank_key(track):
    return (-track.score, -track.level, track.id)


def ranked_tracks(store):
    ordered = list(store.tracks)
    ordered.sort(key=cmp_to_key(compare_tracks))
    return ordered


def top_tracks(store, limit):
    ordered = ranked_tracks(store)
    if limit < len(ordered):
        return ordered[:limit]
    return ordered


def ranking_lines(store, limit):
    selected = top_tracks(store, limit)
    lines = [track_line(track) for track in selected]
    lines.append("TOTAL {}".format(len(selected)))
    return lines
