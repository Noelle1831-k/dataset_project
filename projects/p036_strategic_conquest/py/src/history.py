"""Undo stack: full-state snapshots with capacity-bounded replay."""

CAPACITY = 512


def snapshot(game):
    troops = [terr.troops for terr in game.territories]
    owner = [terr.owner for terr in game.territories]
    gold = [emp.gold for emp in game.empires]
    return {
        "count": game.count,
        "emp": len(game.empires),
        "tick": game.tick,
        "troops": troops,
        "owner": owner,
        "gold": gold,
    }


def push(game):
    snaps = game.history
    if len(snaps) >= CAPACITY:
        del snaps[0]
    snaps.append(snapshot(game))


def clear(game):
    game.history = []


def restore(game, snap):
    if len(game.territories) != snap["count"]:
        game.reset(snap["count"])
    game.tick = snap["tick"]
    for pos in range(snap["count"]):
        terr = game.territories[pos]
        terr.troops = snap["troops"][pos]
        terr.owner = snap["owner"][pos]
    while len(game.empires) > snap["emp"]:
        game.empires.pop()
    for pos in range(len(game.empires)):
        game.empires[pos].gold = snap["gold"][pos]
    game.ready = True


def undo(game, steps):
    snaps = game.history
    if len(snaps) < steps:
        return False
    for _ in range(steps):
        snap = snaps.pop()
        restore(game, snap)
    return True
