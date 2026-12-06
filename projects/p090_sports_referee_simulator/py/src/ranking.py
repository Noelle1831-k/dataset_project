"""Deterministic multi-key player ranking with stable tie-breaking."""

from parser import parse_int


def rank_key(player):
    return (-player["pts"], player["fouls"], player["name"])


def top_players(match, limit):
    ordered = sorted(match["players"], key=rank_key)
    count = limit
    if count > len(ordered):
        count = len(ordered)
    return ordered[:count]


def rank_lines(match, text):
    limit = parse_int(text, 1, 32)
    if limit is None:
        return ["ERR ARGS"]
    chosen = top_players(match, limit)
    lines = ["RANK %d" % len(chosen)]
    position = 0
    for player in chosen:
        position += 1
        lines.append("%d %s pts=%d fouls=%d" % (
            position, player["name"], player["pts"], player["fouls"]))
    lines.append("END")
    return lines
