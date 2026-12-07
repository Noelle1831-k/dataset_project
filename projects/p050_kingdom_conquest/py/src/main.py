"""Stdin to stdout dispatcher for the kingdom conquest engine."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store

DEFAULT_RANK = 3


def dispatch(kingdom, parts):
    command = parser.parse_command(parts[0])
    if command is None:
        return ["ERR SYNTAX"]
    if command == "QUIT":
        if len(parts) != 1:
            return ["ERR SYNTAX"]
        return None
    if command == "INIT":
        return handle_init(kingdom, parts)
    if not kingdom.initialized:
        return ["ERR STATE"]
    if command == "BUILD":
        return handle_build(kingdom, parts)
    if command == "TRAIN":
        return handle_train(kingdom, parts)
    if command == "TICK":
        return handle_tick(kingdom, parts)
    if command == "RAID":
        return handle_raid(kingdom, parts)
    if command == "UNDO":
        return handle_undo(kingdom, parts)
    if command == "QUERY":
        return query.dispatch_query(kingdom, parts)
    if command == "RANK":
        return handle_rank(kingdom, parts)
    if len(parts) != 1:
        return ["ERR SYNTAX"]
    return analytics.stats(kingdom)


def handle_init(kingdom, parts):
    if len(parts) != 4:
        return ["ERR SYNTAX"]
    gold = parser.parse_int(parts[1], 0, 1000000)
    food = parser.parse_int(parts[2], 0, 1000000)
    wood = parser.parse_int(parts[3], 0, 1000000)
    if gold is None or food is None or wood is None:
        return ["ERR ARG"]
    kingdom.reset(gold, food, wood)
    return ["OK INIT gold=%d food=%d wood=%d tick=%d"
            % (kingdom.gold, kingdom.food, kingdom.wood, kingdom.tick)]


def handle_build(kingdom, parts):
    if len(parts) != 3:
        return ["ERR SYNTAX"]
    kind = parser.lower_token(parts[1])
    if kind not in store.BUILD_TYPES:
        return ["ERR ARG"]
    count = parser.parse_int(parts[2], 1, 20)
    if count is None:
        return ["ERR ARG"]
    return mutations.build(kingdom, kind, count)


def handle_train(kingdom, parts):
    if len(parts) != 3:
        return ["ERR SYNTAX"]
    unit = parser.lower_token(parts[1])
    if unit not in store.UNIT_TYPES:
        return ["ERR ARG"]
    count = parser.parse_int(parts[2], 1, 50)
    if count is None:
        return ["ERR ARG"]
    return mutations.train(kingdom, unit, count)


def handle_tick(kingdom, parts):
    if len(parts) != 2:
        return ["ERR SYNTAX"]
    ticks = parser.parse_int(parts[1], 1, 500)
    if ticks is None:
        return ["ERR ARG"]
    return mutations.tick(kingdom, ticks)


def handle_raid(kingdom, parts):
    if len(parts) != 2:
        return ["ERR SYNTAX"]
    target_id = parser.parse_int(parts[1], 1, len(store.TARGET_TABLE))
    if target_id is None:
        return ["ERR ARG"]
    return mutations.raid(kingdom, target_id)


def handle_undo(kingdom, parts):
    if len(parts) > 2:
        return ["ERR SYNTAX"]
    steps = 1
    if len(parts) == 2:
        steps = parser.parse_int(parts[1], 1, store.MAX_HISTORY)
        if steps is None:
            return ["ERR ARG"]
    restored = history.undo(kingdom, steps)
    if restored == 0:
        return ["ERR HISTORY"]
    return ["OK UNDO steps=%d tick=%d" % (restored, kingdom.tick)]


def handle_rank(kingdom, parts):
    if len(parts) > 2:
        return ["ERR SYNTAX"]
    limit = DEFAULT_RANK
    if len(parts) == 2:
        limit = parser.parse_int(parts[1], 1, len(store.TARGET_TABLE))
        if limit is None:
            return ["ERR ARG"]
    return ranking.rank(kingdom, limit)


def run():
    kingdom = store.Kingdom()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        parts = parser.tokenize(line)
        try:
            result = dispatch(kingdom, parts)
        except Exception:
            result = ["ERR SYNTAX"]
        if result is None:
            break
        for entry in result:
            print(entry)


if __name__ == "__main__":
    run()
