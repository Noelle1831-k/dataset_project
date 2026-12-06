"""State transitions for INIT, ADD, MOVE and ACT with their invariants."""

from parser import MAX_BOARD, MAX_CELL, MAX_RESOURCE, MAX_STEPS, is_identifier, parse_int, parse_positive
from store import add_player, collect_cell, get_player, is_ready, cell_value, set_cell


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value


def cmd_init(state, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    ok, n = parse_positive(tokens[1], 1, MAX_BOARD)
    if not ok:
        return ["ERR RANGE"]
    state.reset(n)
    return ["OK INIT " + str(n)]


def cmd_seed(state, tokens):
    if len(tokens) != 3:
        return ["ERR SYNTAX"]
    if not is_ready(state):
        return ["ERR NOBOARD"]
    ok, pos = parse_positive(tokens[1], 0, state.n - 1)
    if not ok:
        return ["ERR RANGE"]
    ok, value = parse_positive(tokens[2], 0, MAX_CELL)
    if not ok:
        return ["ERR RANGE"]
    previous = cell_value(state, pos)
    state.history.append({"kind": "SEED", "cell": pos, "value": previous})
    set_cell(state, pos, value)
    state.tick += 1
    return ["OK SEED %d %d" % (pos, value)]


def cmd_add(state, tokens):
    if len(tokens) != 4:
        return ["ERR SYNTAX"]
    if not is_ready(state):
        return ["ERR NOBOARD"]
    pid = tokens[1]
    if not is_identifier(pid):
        return ["ERR ARG"]
    ok, pos = parse_positive(tokens[2], 0, state.n - 1)
    if not ok:
        return ["ERR RANGE"]
    ok, res = parse_positive(tokens[3], 0, MAX_RESOURCE)
    if not ok:
        return ["ERR RANGE"]
    if get_player(state, pid) is not None:
        return ["ERR DUP"]
    add_player(state, pid, pos, res)
    state.history.append({"kind": "ADD", "id": pid})
    state.tick += 1
    return ["OK ADD %s %d %d" % (pid, pos, res)]


def cmd_move(state, tokens):
    if len(tokens) != 3:
        return ["ERR SYNTAX"]
    if not is_ready(state):
        return ["ERR NOBOARD"]
    pid = tokens[1]
    if not is_identifier(pid):
        return ["ERR ARG"]
    player = get_player(state, pid)
    if player is None:
        return ["ERR NOTFOUND"]
    ok, steps = parse_int(tokens[2])
    if not ok:
        return ["ERR ARG"]
    if steps == 0 or abs(steps) > MAX_STEPS:
        return ["ERR RANGE"]
    cost = abs(steps) * 2
    if cost > player["res"]:
        return ["ERR RESOURCE"]
    target = clamp(player["pos"] + steps, 0, state.n - 1)
    gain = cell_value(state, target)
    state.history.append({
        "kind": "MOVE", "id": pid, "pos": player["pos"], "res": player["res"],
        "score": player["score"], "cell": target, "value": gain,
    })
    collect_cell(state, target)
    player["pos"] = target
    player["res"] = player["res"] - cost
    player["score"] = player["score"] + gain
    state.tick += 1
    return ["OK MOVE %s %d %d %d" % (pid, target, gain, player["res"])]


def cmd_act(state, tokens):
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
    gain = cell_value(state, player["pos"])
    if gain == 0:
        return ["ERR EMPTY"]
    if player["res"] < 1:
        return ["ERR RESOURCE"]
    state.history.append({
        "kind": "ACT", "id": pid, "score": player["score"],
        "cell": player["pos"], "value": gain,
    })
    collect_cell(state, player["pos"])
    player["res"] = player["res"] - 1
    player["score"] = player["score"] + gain
    state.tick += 1
    return ["OK ACT %s %d %d" % (pid, gain, player["score"])]
