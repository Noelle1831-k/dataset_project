"""Deterministic motion ranking with ascending id tie-breaking."""

from parser import is_digit_token, parse_int
from analytics import track_motion


def cmd_rank(store, args):
    if len(args) != 1:
        return "ERR ARG"
    if not is_digit_token(args[0]):
        return "ERR TYPE"
    limit = parse_int(args[0], 1, 1000000)
    if limit is None:
        return "ERR RANGE"
    rows = []
    for track in store.tracks:
        rows.append((track.id, track_motion(track)))
    rows.sort(key=lambda row: (-row[1], row[0]))
    if limit > len(rows):
        limit = len(rows)
    lines = ["RANK %d" % limit]
    i = 0
    while i < limit:
        lines.append("R %d %d %d" % (i + 1, rows[i][0], rows[i][1]))
        i += 1
    return "\n".join(lines)
