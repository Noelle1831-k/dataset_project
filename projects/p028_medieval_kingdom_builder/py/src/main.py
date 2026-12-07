"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import query
import ranking
from parser import is_name, is_type, parse_positive, tokenize
from store import COST, Kingdom, MAX_BUILDINGS, MAX_LEVEL

DEFAULT_RANK = 5
MAX_TICKS = 1000


def do_init(state, tokens):
    if len(tokens) != 4:
        return state, ["ERR ARG"]
    values = []
    for token in tokens[1:]:
        value = parse_positive(token)
        if value is None:
            return state, ["ERR ARG"]
        values.append(value)
    kingdom = Kingdom(values[0], values[1], values[2])
    line = (
        f"OK INIT gold={kingdom.gold} food={kingdom.food} stone={kingdom.stone} "
        "tick=0 buildings=0"
    )
    return kingdom, [line]


def do_build(kingdom, tokens):
    if len(tokens) != 3:
        return ["ERR ARG"]
    name = tokens[1]
    kind = tokens[2]
    if not is_name(name) or not is_type(kind):
        return ["ERR ARG"]
    if kingdom.find(name) >= 0:
        return ["ERR DUP"]
    if len(kingdom.buildings) >= MAX_BUILDINGS:
        return ["ERR RANGE"]
    base = COST[kind]
    if not mutations.can_pay(kingdom, base[0], base[1], base[2]):
        return ["ERR RESOURCE"]
    history.capture(kingdom, "BUILD")
    error = mutations.build(kingdom, name, kind)
    if error is not None:
        history.drop_last(kingdom)
        return [f"ERR {error}"]
    line = (
        f"OK BUILD {name} {kind} level=1 cost={base[0]},{base[1]},{base[2]} "
        f"gold={kingdom.gold} food={kingdom.food} stone={kingdom.stone}"
    )
    return [line]


def do_upgrade(kingdom, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    name = tokens[1]
    index = kingdom.find(name)
    if index < 0:
        return ["ERR MISSING"]
    building = kingdom.buildings[index]
    if building.level >= MAX_LEVEL:
        return ["ERR MAXLEVEL"]
    cost = mutations.upgrade_cost(building)
    if not mutations.can_pay(kingdom, cost[0], cost[1], cost[2]):
        return ["ERR RESOURCE"]
    history.capture(kingdom, "UPGRADE")
    error = mutations.upgrade(kingdom, name)
    if error is not None:
        history.drop_last(kingdom)
        return [f"ERR {error}"]
    line = (
        f"OK UPGRADE {name} level={building.level} "
        f"cost={cost[0]},{cost[1]},{cost[2]} "
        f"gold={kingdom.gold} food={kingdom.food} stone={kingdom.stone}"
    )
    return [line]


def do_demolish(kingdom, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    name = tokens[1]
    index = kingdom.find(name)
    if index < 0:
        return ["ERR MISSING"]
    building = kingdom.buildings[index]
    refund = (building.inv_gold // 2, building.inv_food // 2, building.inv_stone // 2)
    history.capture(kingdom, "DEMOLISH")
    error = mutations.demolish(kingdom, name)
    if error is not None:
        history.drop_last(kingdom)
        return [f"ERR {error}"]
    line = (
        f"OK DEMOLISH {name} refund={refund[0]},{refund[1]},{refund[2]} "
        f"buildings={len(kingdom.buildings)}"
    )
    return [line]


def do_tick(kingdom, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    count = parse_positive(tokens[1])
    if count is None or count < 1 or count > MAX_TICKS:
        return ["ERR RANGE"]
    history.capture(kingdom, "TICK")
    mutations.tick(kingdom, count)
    line = (
        f"OK TICK n={count} tick={kingdom.tick} gold={kingdom.gold} "
        f"food={kingdom.food} stone={kingdom.stone} prestige={kingdom.prestige} "
        f"defense={kingdom.defense} army={kingdom.army}"
    )
    return [line]


def do_undo(kingdom, tokens):
    if len(tokens) != 1:
        return ["ERR ARG"]
    label = history.undo(kingdom)
    if label is None:
        return ["ERR NOHISTORY"]
    line = f"OK UNDO {label} tick={kingdom.tick} buildings={len(kingdom.buildings)}"
    return [line]


def dispatch(kingdom, tokens):
    command = tokens[0]
    if command == "BUILD":
        return do_build(kingdom, tokens)
    if command == "UPGRADE":
        return do_upgrade(kingdom, tokens)
    if command == "DEMOLISH":
        return do_demolish(kingdom, tokens)
    if command == "TICK":
        return do_tick(kingdom, tokens)
    if command == "UNDO":
        return do_undo(kingdom, tokens)
    if command == "STATE":
        if len(tokens) != 1:
            return ["ERR ARG"]
        score = ranking.kingdom_score(kingdom, ranking.score_building)
        return [query.state_line(kingdom, score)]
    if command == "LIST":
        if len(tokens) != 1:
            return ["ERR ARG"]
        return query.list_lines(kingdom, ranking.score_building)
    if command == "RANK":
        if len(tokens) > 2:
            return ["ERR ARG"]
        limit = DEFAULT_RANK
        if len(tokens) == 2:
            limit = parse_positive(tokens[1])
            if limit is None:
                return ["ERR ARG"]
        return ranking.rank_lines(kingdom, limit, ranking.score_building)
    if command == "STATS":
        if len(tokens) != 1:
            return ["ERR ARG"]
        return analytics.stats_lines(kingdom)
    return ["ERR CMD"]


def run(text):
    kingdom = None
    out = []
    for raw in text.splitlines():
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        if tokens[0] == "INIT":
            kingdom, messages = do_init(kingdom, tokens)
        elif kingdom is None:
            messages = ["ERR INIT"]
        else:
            messages = dispatch(kingdom, tokens)
        out.extend(messages)
    return out


def main():
    lines = run(sys.stdin.read())
    for line in lines:
        print(line)


if __name__ == "__main__":
    main()
