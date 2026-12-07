"""State transitions: INIT, TEAM rename and SCORE event creation."""

from parser import valid_name, parse_bounded, same_name
import store


def handle_init(state, args):
    if len(args) != 3:
        return ["ERR INIT_ARGS"]
    if state["active"]:
        return ["ERR STATE"]
    home = args[0]
    away = args[1]
    period = parse_bounded(args[2], 1, 100000)
    if not valid_name(home) or not valid_name(away) or period is None:
        return ["ERR INIT_RANGE"]
    if same_name(home, away):
        return ["ERR INIT_RANGE"]
    store.activate(state, home, away, period)
    return ["OK MATCH home=%s away=%s period=%d" % (home, away, period)]


def parse_side(text):
    folded = text.upper()
    if folded == "HOME":
        return store.HOME
    if folded == "AWAY":
        return store.AWAY
    return -1


def handle_team(state, args):
    if len(args) < 2:
        return ["ERR TEAM_ARGS"]
    if not state["active"]:
        return ["ERR STATE"]
    side = parse_side(args[0])
    if side < 0:
        return ["ERR TEAM_ARGS"]
    name = args[1]
    if not valid_name(name):
        return ["ERR TEAM_RANGE"]
    other = store.team_name(state, 1 - side)
    if same_name(name, other):
        return ["ERR TEAM_DUP"]
    store.rename_team(state, side, name)
    label = "HOME" if side == store.HOME else "AWAY"
    return ["OK TEAM side=%s name=%s" % (label, name)]


def handle_score(state, args):
    if len(args) < 3:
        return ["ERR SCORE_ARGS"]
    if not state["active"]:
        return ["ERR STATE"]
    side = store.side_for_name(state, args[0])
    if side < 0:
        return ["ERR SCORE_TEAM"]
    points = parse_bounded(args[1], 0, 1000)
    if points is None:
        return ["ERR SCORE_POINTS"]
    tick = parse_bounded(args[2], 0, state["period"])
    if tick is None or tick <= state["tick"]:
        return ["ERR SCORE_TICK"]
    event = store.append_event(state, side, points, tick)
    total = store.team_score(state, side)
    return [
        "OK SCORE seq=%d team=%s total=%d tick=%d"
        % (event["seq"], store.team_name(state, side), total, tick)
    ]
