"""Roster filters and small aggregate scans."""

from parser import to_int


def living(game):
    result = []
    for fighter in game.fighters:
        if fighter.hp > 0:
            result.append(fighter)
    return result


def filtered(game, role=None):
    pool = living(game)
    if role is None:
        return pool
    selected = []
    for fighter in pool:
        if fighter.role == role:
            selected.append(fighter)
    return selected


def role_counts(game):
    cowboys = 0
    outlaws = 0
    civilians = 0
    for fighter in living(game):
        if fighter.role == "COWBOY":
            cowboys += 1
        elif fighter.role == "OUTLAW":
            outlaws += 1
        elif fighter.role == "CIVILIAN":
            civilians += 1
    return (cowboys, outlaws, civilians)


def total_hp(game):
    total = 0
    for fighter in living(game):
        total += fighter.hp
    return total


def parse_limit(text):
    return to_int(text)
