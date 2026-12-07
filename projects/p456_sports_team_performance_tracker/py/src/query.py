"""Filtering, ordered listing and team game scans."""

import parser


def sort_by_gid(games):
    """Deterministic byte-order sort on the game identifier."""
    ordered = list(games)
    index = 1
    while index < len(ordered):
        current = ordered[index]
        cursor = index - 1
        while cursor >= 0 and ordered[cursor].gid > current.gid:
            ordered[cursor + 1] = ordered[cursor]
            cursor -= 1
        ordered[cursor + 1] = current
        index += 1
    return ordered


def list_games(st, args):
    if len(args) != 1:
        return ["ERR USAGE"]
    tid = args[0]
    if not parser.valid_id(tid):
        return ["ERR BAD_ID"]
    team = st.find_team(tid)
    if team is None:
        return ["ERR NO_TEAM"]
    games = sort_by_gid(st.games_of(tid))
    if len(games) == 0:
        return ["OK LIST EMPTY"]
    lines = []
    for game in games:
        line = "GAME " + game.gid + " " + game.tid
        line += " " + str(game.goals) + " " + str(game.assists)
        line += " " + str(game.shots) + " " + str(game.poss)
        lines.append(line)
    return lines
