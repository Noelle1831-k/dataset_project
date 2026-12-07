"""Deterministic multi key player ranking with explicit tie breaking."""

import parser as prs


def compare(left, right):
    if left["points"] != right["points"]:
        return -1 if left["points"] > right["points"] else 1
    if left["attack"] != right["attack"]:
        return -1 if left["attack"] > right["attack"] else 1
    if left["name"] < right["name"]:
        return -1
    if left["name"] > right["name"]:
        return 1
    return 0


def ranked_players(players):
    ordered = list(players)
    index = 0
    while index < len(ordered):
        best = index
        scan = index + 1
        while scan < len(ordered):
            if compare(ordered[scan], ordered[best]) < 0:
                best = scan
            scan += 1
        if best != index:
            ordered[index], ordered[best] = ordered[best], ordered[index]
        index += 1
    return ordered


def rank_command(state, args):
    if not state["ready"]:
        return ["ERR NOINIT"]
    if len(args) != 1:
        return ["ERR ARGS"]
    limit = prs.parse_int(args[0], 1, 100)
    if limit is None:
        return ["ERR RANGE"]
    ordered = ranked_players(state["players"])
    if len(ordered) == 0:
        return ["RANK EMPTY"]
    if limit > len(ordered):
        limit = len(ordered)
    lines = []
    for position in range(limit):
        player = ordered[position]
        lines.append("RANK %d %s %s %d" % (position + 1, player["name"],
                                            player["team"], player["points"]))
    return lines
