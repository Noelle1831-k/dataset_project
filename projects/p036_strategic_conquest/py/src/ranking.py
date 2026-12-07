"""Deterministic multi-key empire ranking with explicit tie-breaking."""

from store import NEUTRAL


def sort_key(game, idx):
    emp = game.empires[idx]
    return (-game.owned_count(idx), -game.owned_troops(idx), -emp.gold, emp.name)


def rank(game, args):
    if len(args) != 0:
        return ["ERR SYNTAX"]
    if not game.ready:
        return ["ERR INIT"]
    order = []
    for idx in range(len(game.empires)):
        order.append(idx)
    order.sort(key=lambda idx: sort_key(game, idx))
    lines = ["RANK %d" % len(order)]
    pos = 0
    for idx in order:
        pos += 1
        emp = game.empires[idx]
        lines.append("R %d %s %d %d %d"
                     % (pos, emp.name, game.owned_count(idx),
                        game.owned_troops(idx), emp.gold))
    return lines
