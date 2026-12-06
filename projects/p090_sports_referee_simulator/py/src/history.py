"""Undo stack recording inverse score and foul transitions."""

from store import MAX_HISTORY, find_player


def depth(stack):
    return len(stack)


def push(stack, record):
    if len(stack) >= MAX_HISTORY:
        return False
    stack.append(record)
    return True


def undo(match, stack):
    if len(stack) == 0:
        return ["ERR UNDO"]
    record = stack.pop()
    idx = find_player(match, record["player"])
    if idx < 0:
        return ["ERR UNDO"]
    player = match["players"][idx]
    if record["kind"] == "SCORE":
        player["pts"] -= record["points"]
        match["score"][record["team"]] -= record["points"]
        if len(match["play_log"]) > 0:
            match["play_log"].pop()
        if match["plays"] > 0:
            match["plays"] -= 1
    else:
        player["fouls"] -= 1
        opponent = 1 - record["team"]
        match["score"][opponent] -= record["points"]
        if match["fouls"] > 0:
            match["fouls"] -= 1
        if record["ejected"]:
            player["ejected"] = False
            player["yellow"] = record["yellow_before"]
    return ["OK UNDO %s %s" % (record["kind"], record["player"])]
