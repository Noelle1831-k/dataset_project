"""Action journal and inverse replay for deterministic undo."""

from parser import parse_int
from store import (
    find_team,
    find_player,
    find_player_any,
    remove_team,
)

MAX_HISTORY = 1024


def create_history():
    return {"actions": []}


def record_action(history, action):
    history["actions"].append(action)
    while len(history["actions"]) > MAX_HISTORY:
        del history["actions"][0]


def restore_team(state, snapshot):
    team = find_team(state, snapshot["id"])
    if team is None:
        state["teams"].append(dict(snapshot))
        return
    team.clear()
    team.update(snapshot)


def restore_player(state, snapshot, active):
    player = find_player_any(state, snapshot["id"])
    if player is None:
        restored = dict(snapshot)
        restored["active"] = active
        state["players"].append(restored)
        return
    player.clear()
    player.update(snapshot)
    player["active"] = active


def undo_one(state, history):
    action = history["actions"].pop()
    kind = action["kind"]
    if kind == "INIT":
        remove_team(state, action["team_id"])
    elif kind == "SIGN":
        player = find_player(state, action["player_id"])
        if player is not None:
            player["active"] = False
        restore_team(state, action["team"])
    elif kind == "TRAIN":
        restore_team(state, action["team"])
        restore_player(state, action["player"], True)
    elif kind == "RELEASE":
        restore_team(state, action["team"])
        restore_player(state, action["player"], True)
    elif kind == "MATCH":
        restore_team(state, action["team_a"])
        restore_team(state, action["team_b"])
    return True


def cmd_undo(state, history, raw_steps):
    steps = parse_int(raw_steps)
    if steps is None:
        return "ERR SYNTAX"
    if steps < 1 or steps > MAX_HISTORY:
        return "ERR VALUE"
    reverted = 0
    while reverted < steps and history["actions"]:
        undo_one(state, history)
        reverted += 1
    return "OK UNDO {} {}".format(reverted, len(history["actions"]))
