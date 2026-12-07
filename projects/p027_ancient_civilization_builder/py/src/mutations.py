from parser import valid_kind, parse_uint
from store import COSTS, find_item, add_item
from history import push, discard_last

MAX_RESOURCE = 1000000000


def check_resources(state, kind):
    gold_cost, faith_cost = COSTS[kind]
    if state["gold"] < gold_cost:
        return "ERR NO_GOLD"
    if state["faith"] < faith_cost:
        return "ERR NO_FAITH"
    return None


def apply_build(state, kind, workers):
    err = check_resources(state, kind)
    if err is not None:
        return err
    gold_cost, faith_cost = COSTS[kind]
    state["gold"] -= gold_cost
    state["faith"] -= faith_cost
    item = add_item(state, kind, workers)
    return "OK %d" % item["id"]


def apply_upgrade(state, sid):
    item = find_item(state, sid)
    if item is None:
        return "ERR NOT_FOUND"
    if not item["active"]:
        return "ERR INACTIVE"
    if item["level"] >= 5:
        return "ERR MAX_LEVEL"
    cost = 15 * item["level"]
    if state["gold"] < cost:
        return "ERR NO_GOLD"
    state["gold"] -= cost
    item["level"] += 1
    return "OK %d %d" % (item["id"], item["level"])


def apply_raze(state, sid):
    item = find_item(state, sid)
    if item is None:
        return "ERR NOT_FOUND"
    if not item["active"]:
        return "ERR INACTIVE"
    item["active"] = False
    return "OK %d" % item["id"]


def total_workers(state):
    total = 0
    for it in state["items"]:
        if it["active"]:
            total += it["workers"]
    return total


def clamp(value):
    if value > MAX_RESOURCE:
        return MAX_RESOURCE
    if value < 0:
        return 0
    return value


def tick_income(state):
    for it in state["items"]:
        if not it["active"]:
            continue
        workers = it["workers"]
        if it["kind"] == "HOUSE":
            state["gold"] += workers
            state["food"] += workers * 2
        elif it["kind"] == "TEMPLE":
            state["gold"] += 1
            state["faith"] += workers
        elif it["kind"] == "MARKET":
            state["gold"] += workers * 3


def apply_step(state, ticks):
    for _ in range(ticks):
        state["turn"] += 1
        tick_income(state)
        consumed = total_workers(state) // 2
        state["food"] -= consumed
        if state["food"] < 0:
            state["food"] = 0
            state["famine"] += 1
        if state["turn"] % 5 == 0:
            state["faith"] = state["faith"] * 2
        state["gold"] = clamp(state["gold"])
        state["food"] = clamp(state["food"])
        state["faith"] = clamp(state["faith"])
    return "OK %d %d %d %d" % (state["turn"], state["gold"], state["food"], state["faith"])


def dispatch_mutation(state, verb, tokens):
    if verb == "BUILD":
        kind = valid_kind(tokens[1])
        if kind is None:
            return "ERR BAD_KIND"
        workers = parse_uint(tokens[2], 0, 99)
        if workers is None:
            return "ERR BAD_NUM"
        push(state)
        out = apply_build(state, kind, workers)
        if out.startswith("ERR "):
            discard_last(state)
        return out
    if verb == "UPGRADE":
        sid = parse_uint(tokens[1], 0, 100000000)
        if sid is None:
            return "ERR BAD_NUM"
        push(state)
        out = apply_upgrade(state, sid)
        if out.startswith("ERR "):
            discard_last(state)
        return out
    if verb == "RAZE":
        sid = parse_uint(tokens[1], 0, 100000000)
        if sid is None:
            return "ERR BAD_NUM"
        push(state)
        out = apply_raze(state, sid)
        if out.startswith("ERR "):
            discard_last(state)
        return out
    if verb == "STEP":
        ticks = parse_uint(tokens[1], 1, 100)
        if ticks is None:
            return "ERR BAD_NUM"
        push(state)
        return apply_step(state, ticks)
    return "ERR UNKNOWN"
