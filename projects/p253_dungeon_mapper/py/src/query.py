"""Predicate filtering, ordered scans, and graph connectivity queries."""
from parser import CliError
import store


def filter_tiles(state, kind):
    store.ensure_ready(state)
    result = []
    for tile_id, tile in state["tiles"].items():
        if kind == 0 or tile["kind"] == kind:
            result.append((tile_id, tile))
    result.sort(key=lambda pair: pair[0])
    return result


def component_stats(state):
    store.ensure_ready(state)
    identifiers = list(state["tiles"].keys())
    if len(identifiers) == 0:
        return (0, 0)
    adjacency = {}
    for tile_id in identifiers:
        adjacency[tile_id] = []
    for edge in state["edges"]:
        left = edge[0]
        right = edge[1]
        adjacency[left].append(right)
        adjacency[right].append(left)
    seen = set()
    components = 0
    largest = 0
    for start in identifiers:
        if start in seen:
            continue
        components += 1
        size = 0
        stack = [start]
        seen.add(start)
        while len(stack) > 0:
            current = stack.pop()
            size += 1
            for neighbour in adjacency[current]:
                if neighbour not in seen:
                    seen.add(neighbour)
                    stack.append(neighbour)
        if size > largest:
            largest = size
    return (components, largest)
