"""Integer-only aggregate reports for a skill build."""

import store


def median_power(state):
    powers = sorted(node["power"] for node in state["nodes"].values()
                    if node["learned"])
    size = len(powers)
    if size == 0:
        return 0
    if size % 2 == 1:
        return powers[size // 2]
    return (powers[size // 2 - 1] + powers[size // 2]) // 2


def average_power(state):
    learned = store.learned_count(state)
    if learned == 0:
        return 0
    total = 0
    for node in state["nodes"].values():
        if node["learned"]:
            total += node["power"]
    return total // learned


def score(state):
    power = 0
    for node in state["nodes"].values():
        if node["learned"]:
            power += node["power"]
    used = store.used_points(state)
    return power * 100 // max(1, used)


def report(state):
    nodes = store.node_count(state)
    learned = store.learned_count(state)
    used = store.used_points(state)
    remaining = state["total"] - used
    power = 0
    for node in state["nodes"].values():
        if node["learned"]:
            power += node["power"]
    avg = average_power(state)
    med = median_power(state)
    return "STATS nodes={} learned={} remaining={} used={} power={} avg={} median={} score={}".format(
        nodes, learned, remaining, used, power, avg, med, score(state))
