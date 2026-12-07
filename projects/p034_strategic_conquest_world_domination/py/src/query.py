"""Read-only filters, territory scans, adjacency and shortest paths."""

from parser import csv_ids
from store import find_region, get_faction, neighbor_ids


def territory_line(region):
    return ("T id=" + str(region["id"]) + " name=" + region["name"] + " owner=" + region["owner"] +
            " terrain=" + region["terrain"] + " troops=" + str(region["troops"]) +
            " defense=" + str(region["defense"]) + " income=" + str(region["income"]) +
            " neighbors=" + csv_ids(region["neighbors"]))


def faction_line(faction):
    return ("F name=" + faction["name"] + " gold=" + str(faction["gold"]) +
            " territories=" + str(faction["territories"]) + " troops=" + str(faction["troops"]) +
            " income=" + str(faction["income"]))


def report_state(game, owner=None):
    lines = ["STATE turn=" + str(game["turn"]) + " scenario=" + str(game["scenario"]) +
             " max_turns=" + str(game["max_turns"])]
    for faction in game["factions"]:
        if owner is None or faction["name"] == owner:
            lines.append(faction_line(faction))
    for region in game["regions"]:
        if owner is None or region["owner"] == owner:
            lines.append(territory_line(region))
    return lines


def report_territory(game, region_id):
    region = find_region(game, region_id)
    if region is None:
        return None
    return ["TERRITORY id=" + str(region_id), territory_line(region)]


def report_owner(game, owner):
    faction = get_faction(game, owner)
    if faction is None:
        return None
    lines = ["OWNER name=" + owner, faction_line(faction)]
    for region in game["regions"]:
        if region["owner"] == owner:
            lines.append(territory_line(region))
    return lines


def report_adjacent(game, region_id):
    region = find_region(game, region_id)
    if region is None:
        return None
    return ["ADJ id=" + str(region_id) + " neighbors=" + csv_ids(region["neighbors"])]


def shortest_path(game, start_id, end_id):
    previous = {start_id: None}
    queue = [start_id]
    head = 0
    while head < len(queue):
        current = queue[head]
        head += 1
        if current == end_id:
            break
        for neighbor in neighbor_ids(game, current):
            if neighbor not in previous:
                previous[neighbor] = current
                queue.append(neighbor)
    if end_id not in previous:
        return []
    route = []
    cursor = end_id
    while cursor is not None:
        route.append(cursor)
        cursor = previous[cursor]
    route.reverse()
    return route


def report_path(game, start_id, end_id):
    if find_region(game, start_id) is None or find_region(game, end_id) is None:
        return None
    route = shortest_path(game, start_id, end_id)
    return ("PATH from=" + str(start_id) + " to=" + str(end_id) + " hops=" + str(len(route) - 1) +
            " route=" + csv_ids(route))
