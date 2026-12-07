"""Deterministic tile points and multi-key top-K ranking."""
from parser import CliError
import query
import store


def tile_points(tile):
    value = tile["value"]
    kind = tile["kind"]
    if kind == 1:
        return 8 + value
    if kind == 2:
        return 5 + value // 2
    if kind == 3:
        return -(6 + value)
    if kind == 4:
        return 12 + value * 2
    return 0


def rank_tiles(state, k, kind):
    store.ensure_ready(state)
    if k < 1 or k > store.MAX_TILES:
        raise CliError("LIMIT")
    scored = []
    for tile_id, tile in query.filter_tiles(state, kind):
        scored.append((tile_id, tile_points(tile)))
    scored.sort(key=lambda pair: (-pair[1], pair[0]))
    if len(scored) > k:
        scored = scored[:k]
    return scored


def format_top(state, k, kind):
    scored = rank_tiles(state, k, kind)
    pieces = []
    for tile_id, points in scored:
        pieces.append(tile_id + ":" + str(points))
    if len(pieces) == 0:
        return "TOP 0"
    return "TOP " + str(len(pieces)) + " " + " ".join(pieces)
