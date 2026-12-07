"""Filtering scans and deterministic node formatting."""

import parser
import mutations
import ranking
import store


def format_node(node):
    learned = 1 if node["learned"] else 0
    return "NODE {} {} {} {} {} {}".format(
        node["id"], node["name"], node["cost"], node["power"],
        node["prereq"], learned)


def scan_all(state):
    return sorted(state["nodes"].values(), key=lambda n: n["id"])


def scan_cost(state, low, high):
    result = []
    for node in state["nodes"].values():
        if node["cost"] >= low and node["cost"] <= high:
            result.append(node)
    result.sort(key=lambda n: n["id"])
    return result


def scan_name(state, text):
    result = []
    for node in state["nodes"].values():
        if text in node["name"]:
            result.append(node)
    result.sort(key=lambda n: n["id"])
    return result


def execute(state, args):
    if len(args) == 0:
        return "ARGS", []
    mode = args[0]
    if mode == "ALL":
        if len(args) != 1:
            return "ARGS", []
        nodes = scan_all(state)
    elif mode == "LEARNED":
        if len(args) != 1:
            return "ARGS", []
        nodes = [n for n in scan_all(state) if n["learned"]]
    elif mode == "READY":
        if len(args) != 1:
            return "ARGS", []
        nodes = mutations.ready_nodes(state)
        nodes.sort(key=lambda n: (n["cost"], n["id"]))
    elif mode == "NAME":
        if len(args) != 2:
            return "ARGS", []
        nodes = scan_name(state, args[1])
    elif mode == "COST":
        if len(args) != 3:
            return "ARGS", []
        low = parser.parse_range(args[1], 0, 1000000)
        high = parser.parse_range(args[2], 0, 1000000)
        if low is None or high is None:
            return "ARGS", []
        if low > high:
            return "ARGS", []
        nodes = scan_cost(state, low, high)
    elif mode == "TOP":
        if len(args) != 2:
            return "ARGS", []
        k = parser.parse_range(args[1], 0, 1000000000)
        if k is None:
            return "ARGS", []
        ranked = ranking.rank_learned(state, k)
        lines = ["RANK {} {} {} {} {}".format(
            pos, node["id"], node["name"], node["power"], node["cost"])
            for pos, node in enumerate(ranked, 1)]
        return None, lines if lines else ["EMPTY"]
    else:
        return "MODE", []
    lines = [format_node(node) for node in nodes]
    return None, lines if lines else ["EMPTY"]
