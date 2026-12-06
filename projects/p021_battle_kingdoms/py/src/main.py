"""stdin -> stdout command router and execution loop."""

import sys

import analytics
import history as history_mod
import mutations
import parser
import query
import ranking
import store as store_mod


def _numbers(tokens):
    values = []
    for token in tokens:
        value = parser.parse_int(token)
        if value is None:
            return None
        values.append(value)
    return values


def _mutate(store, state, action, args):
    snap = store.snapshot()
    result = action(*args)
    if not result.startswith("ERR"):
        state.push(snap)
    return result


def handle_add(store, state, args):
    if len(args) != 7:
        return "ERR SYNTAX"
    terrain = parser.parse_enum(args[2], store_mod.TERRAINS)
    if terrain is None or not parser.valid_name(args[0]) or not parser.valid_name(args[1]):
        return "ERR ARG"
    nums = _numbers(args[3:7])
    if nums is None:
        return "ERR ARG"
    return _mutate(store, state, mutations.add_kingdom, (store, args[0], args[1], terrain) + tuple(nums))


def handle_build(store, state, args):
    if len(args) != 3:
        return "ERR SYNTAX"
    kind = parser.parse_enum(args[1], store_mod.BUILD_COSTS.keys())
    count = parser.parse_int(args[2])
    if kind is None or count is None:
        return "ERR ARG"
    return _mutate(store, state, mutations.build, (store, args[0], kind, count))


def handle_train(store, state, args):
    if len(args) != 3:
        return "ERR SYNTAX"
    unit = parser.parse_enum(args[1], store_mod.UNIT_COSTS.keys())
    units = parser.parse_int(args[2])
    if unit is None or units is None:
        return "ERR ARG"
    return _mutate(store, state, mutations.train, (store, args[0], unit, units))


def handle_battle(store, state, args):
    if len(args) != 3:
        return "ERR SYNTAX"
    units = parser.parse_int(args[2])
    if units is None:
        return "ERR ARG"
    return _mutate(store, state, mutations.battle, (store, args[0], args[1], units))


def handle_tick(store, state, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    turns = parser.parse_int(args[0])
    if turns is None or turns < 1 or turns > 99:
        return "ERR ARG"
    return _mutate(store, state, mutations.tick, (store, turns))


def execute(store, state, parts):
    command = parts[0].upper()
    args = parts[1:]
    if command == "ADD":
        return handle_add(store, state, args)
    if command == "BUILD":
        return handle_build(store, state, args)
    if command == "TRAIN":
        return handle_train(store, state, args)
    if command == "BATTLE":
        return handle_battle(store, state, args)
    if command == "TICK":
        return handle_tick(store, state, args)
    if command == "UNDO":
        if len(args) > 1:
            return "ERR SYNTAX"
        steps = 1 if not args else parser.parse_int(args[0])
        if steps is None:
            return "ERR ARG"
        return state.undo(store, steps)
    if command == "STATE":
        if len(args) > 1:
            return "ERR SYNTAX"
        return query.state(store, args[0] if args else None)
    if command == "RANK":
        if len(args) != 1:
            return "ERR SYNTAX"
        limit = parser.parse_int(args[0])
        if limit is None:
            return "ERR ARG"
        return ranking.rank(store, limit)
    if command == "STATS":
        if args:
            return "ERR SYNTAX"
        return analytics.stats(store, state.depth(), state.total())
    return "ERR SYNTAX"


def main():
    store = store_mod.Store()
    state = history_mod.History()
    for line in sys.stdin:
        if line.strip() == "":
            continue
        parts = parser.tokenize(line)
        if not parts:
            continue
        if parts[0].upper() == "QUIT":
            break
        print(execute(store, state, parts))
    return 0


if __name__ == "__main__":
    sys.exit(main())
