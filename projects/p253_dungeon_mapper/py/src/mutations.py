"""Validated state transitions for tiles and undirected links."""
from parser import CliError
import history
import store


def add_tile(state, tile_id, kind, x, y, value):
    store.ensure_ready(state)
    if store.find_tile(state, tile_id) is not None:
        raise CliError("EXISTS")
    if len(state["tiles"]) >= store.MAX_TILES:
        raise CliError("CAPACITY")
    if x < 0 or x >= state["w"] or y < 0 or y >= state["h"]:
        raise CliError("RANGE")
    if value < 0 or value > 999:
        raise CliError("RANGE")
    if store.position_owner(state, x, y) is not None:
        raise CliError("POS")
    history.record(state)
    state["tiles"][tile_id] = {
        "kind": kind,
        "x": x,
        "y": y,
        "value": value,
    }
    return tile_id


def edit_tile(state, tile_id, x, y, value):
    store.ensure_ready(state)
    tile = store.find_tile(state, tile_id)
    if tile is None:
        raise CliError("MISSING")
    if x < 0 or x >= state["w"] or y < 0 or y >= state["h"]:
        raise CliError("RANGE")
    if value < 0 or value > 999:
        raise CliError("RANGE")
    owner = store.position_owner(state, x, y)
    if owner is not None and owner != tile_id:
        raise CliError("POS")
    history.record(state)
    tile["x"] = x
    tile["y"] = y
    tile["value"] = value
    return tile_id


def delete_tile(state, tile_id):
    store.ensure_ready(state)
    tile = store.find_tile(state, tile_id)
    if tile is None:
        raise CliError("MISSING")
    history.record(state)
    del state["tiles"][tile_id]
    kept = []
    for edge in state["edges"]:
        if edge[0] != tile_id and edge[1] != tile_id:
            kept.append(edge)
    state["edges"] = kept
    return tile_id


def link_tiles(state, first, second):
    store.ensure_ready(state)
    if store.find_tile(state, first) is None:
        raise CliError("MISSING")
    if store.find_tile(state, second) is None:
        raise CliError("MISSING")
    if first == second:
        raise CliError("DUP")
    if len(state["edges"]) >= store.MAX_EDGES:
        raise CliError("CAPACITY")
    for edge in state["edges"]:
        if (edge[0] == first and edge[1] == second) or (
            edge[0] == second and edge[1] == first
        ):
            raise CliError("DUP")
    history.record(state)
    state["edges"].append((first, second))
    return (first, second)
