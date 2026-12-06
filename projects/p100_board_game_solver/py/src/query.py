"""Read-only queries: player state, board dump and helper predicates."""

from parser import is_identifier
from store import get_player, in_bounds, is_ready


def player_state_line(player):
    return "STATE %s %d %d %d" % (player["id"], player["pos"], player["res"], player["score"])


def cmd_query(state, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    if not is_ready(state):
        return ["ERR NOBOARD"]
    pid = tokens[1]
    if not is_identifier(pid):
        return ["ERR ARG"]
    player = get_player(state, pid)
    if player is None:
        return ["ERR NOTFOUND"]
    return [player_state_line(player)]


def board_line(state):
    parts = ["CELLS", str(state.n)]
    for index in range(state.n):
        parts.append(str(state.cells[index]))
    return " ".join(parts)


def cmd_cells(state, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    if not is_ready(state):
        return ["ERR NOBOARD"]
    return [board_line(state)]


def cell_at(state, pos):
    if not in_bounds(state, pos):
        return 0
    return state.cells[pos]


def active_players(state):
    result = []
    for pid in sorted(state.players.keys()):
        result.append(state.players[pid])
    return result
