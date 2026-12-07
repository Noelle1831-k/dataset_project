"""Stdin -> stdout command loop for the Battle Strategy engine."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def init_command(world, log, tokens):
    if len(tokens) != 3:
        return ["ERR ARGS"]
    sectors = parser.parse_positive(tokens[1])
    if sectors is None or sectors > store.MAX_SECTORS:
        return ["ERR SECTOR"]
    supply = parser.parse_non_negative(tokens[2])
    if supply is None or supply > 100000:
        return ["ERR SUPPLY"]
    store.reset_world(world, sectors, supply)
    log.clear()
    return ["OK INIT %d %d" % (sectors, supply)]


def state_command(world, tokens):
    if len(tokens) != 1:
        return ["ERR ARGS"]
    units = []
    for unit in world["units"]:
        units.append(unit)
    units.sort(key=lambda unit: unit["id"])
    active = store.count_status(world, store.ACTIVE)
    defeated = store.count_status(world, store.DEFEATED)
    out = ["STATE %d %d %d %d %d" % (
        world["sectors"], world["supply_left"], active, defeated, len(units))]
    for unit in units:
        out.append("U %d %s %d %d %s" % (
            unit["id"], unit["name"], unit["power"], unit["sector"],
            store.STATUS_NAMES[unit["status"]]))
    return out


def handle(world, log, line):
    tokens = parser.tokenize(line)
    if len(tokens) == 0:
        return [], True
    command = tokens[0].upper()
    if command == "QUIT":
        return [], False
    if command == "INIT":
        return init_command(world, log, tokens), True
    if not world["ready"]:
        return ["ERR STATE"], True
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARGS"], True
        left = history.undo(world, log)
        if left is None:
            return ["ERR UNDO_EMPTY"], True
        return ["OK UNDO %d" % left], True
    if command == "STATE":
        return state_command(world, tokens), True
    if command == "QUERY":
        return query.query(world, tokens), True
    if command == "RANK":
        return ranking.rank(world, tokens), True
    if command == "STATS":
        return analytics.stats(world, tokens), True
    if command == "DEPLOY":
        history.push(log, world)
        reply = mutations.deploy(world, tokens)
    elif command == "MOVE":
        history.push(log, world)
        reply = mutations.move(world, tokens)
    elif command == "ACT":
        history.push(log, world)
        reply = mutations.act(world, tokens)
    else:
        return ["ERR UNKNOWN"], True
    if reply.startswith("ERR") and len(log) > 0:
        log.pop()
    return [reply], True


def main():
    world = store.new_world()
    log = []
    for raw in sys.stdin:
        lines, keep_going = handle(world, log, raw)
        for line in lines:
            print(line)
        sys.stdout.flush()
        if not keep_going:
            return 0
    return 0


if __name__ == "__main__":
    sys.exit(main())
