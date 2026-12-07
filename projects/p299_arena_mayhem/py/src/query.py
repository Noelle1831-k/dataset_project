"""Read-only query handlers: fighter, cell, alive, range, weapon and top-K."""

from parser import CmdError, parse_id, parse_int, parse_bounded, parse_uint, require_arity
from store import WEAPONS, manhattan
import ranking as rank_mod

QUERY_MAX_RADIUS = 64


def _cell_ids(arena, x, y):
    ids = []
    for f in arena.fighters:
        if f["alive"] and f["x"] == x and f["y"] == y:
            ids.append(f["id"])
    ids.sort()
    return ids


def _in_range(arena, x, y, radius):
    rows = []
    for f in arena.fighters:
        if not f["alive"]:
            continue
        dist = manhattan(f["x"], f["y"], x, y)
        if dist <= radius:
            rows.append((dist, f["id"]))
    rows.sort()
    return rows


def _by_weapon(arena, name):
    ids = []
    for f in arena.fighters:
        if f["alive"] and f["weapon"] == name:
            ids.append(f["id"])
    ids.sort()
    return ids


def do_query(arena, args):
    if len(args) == 0:
        raise CmdError("SYNTAX")
    kind = args[0]
    if kind == "FIGHTER":
        require_arity(args, 2)
        fid = parse_id(args[1])
        f = arena.find(fid)
        if f is None:
            raise CmdError("ID")
        alive = 1 if f["alive"] else 0
        return ["OK FIGHTER %s %d %d %d %d %s %d %d"
                % (fid, f["x"], f["y"], f["hp"], f["armor"], f["weapon"], alive, f["kills"])]
    if kind == "CELL":
        require_arity(args, 3)
        x = parse_int(args[1])
        y = parse_int(args[2])
        if x < 0 or y < 0 or x >= arena.width or y >= arena.height:
            raise CmdError("RANGE")
        ids = _cell_ids(arena, x, y)
        parts = ["OK CELL", str(x), str(y), str(len(ids))]
        parts.extend(ids)
        return [" ".join(parts)]
    if kind == "ALIVE":
        require_arity(args, 1)
        return ["OK ALIVE %d" % arena.alive_count()]
    if kind == "RANGE":
        require_arity(args, 4)
        x = parse_int(args[1])
        y = parse_int(args[2])
        radius = parse_uint(args[3])
        if x < 0 or y < 0 or x >= arena.width or y >= arena.height:
            raise CmdError("RANGE")
        if radius > QUERY_MAX_RADIUS:
            raise CmdError("ARG")
        rows = _in_range(arena, x, y, radius)
        parts = ["OK RANGE %d" % len(rows)]
        for dist, fid in rows:
            parts.append(fid)
            parts.append(str(dist))
        return [" ".join(parts)]
    if kind == "WEAPON":
        require_arity(args, 2)
        name = args[1]
        if name not in WEAPONS:
            raise CmdError("ARG")
        ids = _by_weapon(arena, name)
        parts = ["OK WEAPON", name, str(len(ids))]
        parts.extend(ids)
        return [" ".join(parts)]
    if kind == "TOP":
        require_arity(args, 2)
        limit = parse_bounded(args[1], 1, 128)
        rows = rank_mod.top_k(arena.fighters, limit)
        parts = ["OK TOP %d" % len(rows)]
        for f in rows:
            parts.append(f["id"])
            parts.append(str(f["kills"]))
            parts.append(str(f["hp"]))
        return [" ".join(parts)]
    raise CmdError("CMD")
