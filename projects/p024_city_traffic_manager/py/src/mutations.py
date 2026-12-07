"""Creating, updating, demolishing and advancing city state."""

import history
import parser

MAX_BUDGET = 1000000000
MAX_COST = 1000000000
MAX_CAP = 100000
MAX_DEMAND = 100000
MAX_TIMING = 100000


def cmd_init(city, tokens):
    if not parser.has_arity(tokens, 1):
        return ["ERR ARG"]
    budget = parser.parse_range(tokens[1], 0, MAX_BUDGET)
    if budget is None:
        return ["ERR ARG"]
    if city.initialized:
        return ["ERR STATE"]
    city.reset(budget)
    return ["OK %d" % budget]


def cmd_add(city, tokens, recorder):
    if not parser.has_arity(tokens, 6):
        return ["ERR ARG"]
    road_id = tokens[1]
    src = tokens[2]
    dst = tokens[3]
    if not parser.is_name(road_id) or not parser.is_name(src):
        return ["ERR ARG"]
    if not parser.is_name(dst) or src == dst:
        return ["ERR ARG"]
    cap = parser.parse_range(tokens[4], 1, MAX_CAP)
    demand = parser.parse_range(tokens[5], 0, MAX_DEMAND)
    cost = parser.parse_range(tokens[6], 0, MAX_COST)
    if cap is None or demand is None or cost is None:
        return ["ERR ARG"]
    if city.road_index(road_id) >= 0:
        return ["ERR DUP"]
    if cost > city.budget:
        return ["ERR BUDGET"]
    road = city.flush_road()
    road["id"] = road_id
    road["src"] = src
    road["dst"] = dst
    road["cap"] = cap
    road["demand"] = demand
    road["cost"] = cost
    city.add_road(road)
    city.budget -= cost
    recorder.record_add(road_id, cost)
    return ["OK %s %d" % (road_id, city.budget)]


def cmd_drop(city, tokens, recorder):
    if not parser.has_arity(tokens, 1):
        return ["ERR ARG"]
    road_id = tokens[1]
    if not parser.is_name(road_id):
        return ["ERR ARG"]
    index = city.road_index(road_id)
    if index < 0:
        return ["ERR NOENT"]
    road = city.roads[index]
    refund = road["cost"] // 2
    city.drop_road(index)
    city.budget += refund
    recorder.record_drop(road, index, refund)
    return ["OK %s %d %d" % (road_id, refund, city.budget)]


def cmd_signal(city, tokens, recorder):
    if not parser.has_arity(tokens, 3):
        return ["ERR ARG"]
    node = tokens[1]
    if not parser.is_name(node):
        return ["ERR ARG"]
    green = parser.parse_range(tokens[2], 1, MAX_TIMING)
    cycle = parser.parse_range(tokens[3], 1, MAX_TIMING)
    if green is None or cycle is None or green > cycle:
        return ["ERR ARG"]
    previous = city.signal(node)
    if previous is None:
        recorder.record_signal(node, None)
    else:
        recorder.record_signal(node, dict(previous))
    city.set_signal(node, green, cycle)
    return ["OK %s %d %d" % (node, green, cycle)]


def cmd_step(city, tokens, recorder):
    if not parser.has_arity(tokens, 1):
        return ["ERR ARG"]
    ticks = parser.parse_int(tokens[1])
    if ticks is None:
        return ["ERR ARG"]
    if ticks < 1 or ticks > 1000:
        return ["ERR RANGE"]
    before = city.moved
    snap = history.snapshot_step(city, before)
    for _ in range(ticks):
        city.tick += 1
        for road in city.roads:
            signal = city.signal(road["src"])
            if signal is None:
                opened = True
            else:
                opened = (city.tick % signal["cycle"]) < signal["green"]
            avail = road["queue"] + road["demand"]
            if opened:
                flow = min(road["cap"], avail)
            else:
                flow = 0
            road["queue"] = avail - flow
            road["flow"] = flow
            road["moved"] += flow
            city.arrived += road["demand"]
            city.moved += flow
            city.delay += road["queue"]
        city.record_peak()
    recorder.record_step(snap)
    return ["STEP %d %d %d" % (city.tick, city.moved - before, city.total_queued())]
