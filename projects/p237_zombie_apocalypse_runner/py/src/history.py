"""Undo stack: snapshot capture, discard and inverse replay."""

from parser import ParseError
from store import SNAP_LIMIT, Survivor


def capture(world):
    """Freeze the entire mutable world into a plain tuple snapshot."""
    rows = []
    for s in world.survivors:
        rows.append((s.sid, s.char, s.zone, s.hp, s.max_hp, s.stam,
                     s.max_stam, s.atk, s.deff, s.supply, s.score, s.alive))
    return (world.tick, world.escaped, list(world.threat), rows)


def push(world):
    """Record a pre-mutation snapshot, dropping the oldest beyond the limit."""
    world.snaps.append(capture(world))
    if len(world.snaps) > SNAP_LIMIT:
        world.snaps.pop(0)


def discard(world):
    """Drop the snapshot pushed for a mutation that failed validation."""
    if world.snaps:
        world.snaps.pop()


def rebuild(world, rows):
    """Recreate survivor objects and the positional index from rows."""
    world.survivors = []
    world.index = {}
    for row in rows:
        s = Survivor(row[0], row[1], row[2])
        s.hp = row[3]
        s.max_hp = row[4]
        s.stam = row[5]
        s.max_stam = row[6]
        s.atk = row[7]
        s.deff = row[8]
        s.supply = row[9]
        s.score = row[10]
        s.alive = row[11]
        world.index[s.sid] = len(world.survivors)
        world.survivors.append(s)


def cmd_undo(world, tokens):
    """Pop the newest snapshot and restore the whole world state."""
    if len(tokens) != 1:
        raise ParseError("ARG")
    if not world.snaps:
        raise ParseError("NOUNDO")
    snap = world.snaps.pop()
    world.tick = snap[0]
    world.escaped = snap[1]
    world.threat = list(snap[2])
    rebuild(world, snap[3])
    return "UNDO %d %d" % (world.tick, len(world.snaps))
