"""Player listing, filtering, and merge of the ranking view."""

import parser
import ranking
import store


def render_player(player):
    """One canonical player record line: id role skill fatigue salary power."""
    return "PLAYER %s %s %d %d %d %d" % (
        player["id"],
        player["role"],
        player["skill"],
        player["fatigue"],
        player["salary"],
        store.player_power(player),
    )


def sorted_by_id(players):
    arr = list(players)
    arr.sort(key=lambda player: player["id"])
    return arr


def listing(players):
    lines = []
    for player in sorted_by_id(players):
        lines.append(render_player(player))
    lines.append("END %d" % len(players))
    return lines


def cmd_query(state, tokens):
    if len(tokens) == 2 and tokens[1] == "all":
        return listing(state["players"])
    if len(tokens) == 3 and tokens[1] == "role":
        role = parser.parse_role(tokens[2])
        if role is None:
            return ["ERR ARG"]
        picked = []
        for player in state["players"]:
            if player["role"] == role:
                picked.append(player)
        return listing(picked)
    if len(tokens) == 3 and tokens[1] == "min":
        floor = parser.parse_int(tokens[2], 0, 99)
        if floor is None:
            return ["ERR ARG"]
        picked = []
        for player in state["players"]:
            if player["skill"] >= floor:
                picked.append(player)
        return listing(picked)
    if len(tokens) == 3 and tokens[1] == "top":
        limit = parser.parse_int(tokens[2], 1, 30)
        if limit is None:
            return ["ERR ARG"]
        return ranking.view(state, limit)
    return ["ERR ARG"]


def cmd_state(state, tokens):
    if len(tokens) != 1:
        return ["ERR ARG"]
    used = len(state["players"])
    lines = [
        "STATE tick=%d budget=%d roster=%d/%d points=%d"
        % (state["tick"], state["budget"], used, state["roster_limit"], state["points"]),
        "STATE record w=%d d=%d l=%d matches=%d"
        % (state["wins"], state["draws"], state["losses"], state["matches"]),
    ]
    lines.extend(listing(state["players"]))
    return lines
