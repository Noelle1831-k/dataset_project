"""Predicate filtering, stable ordering, and top-K leaderboard rendering."""

from lexer import decode_int, require_keys
from domain import ACTIVE, DESTROYED, ENEMY_TYPES, valid_kind, valid_status


def selected_enemies(reg, kind=None, status=None, minhp=0):
    """Filter repository entities by optional kind, lifecycle, and hp floor."""
    rows = []
    for enemy in reg.ordered():
        if kind is not None and enemy.kind != kind:
            continue
        if status is not None and enemy.status != status:
            continue
        if enemy.hp < minhp:
            continue
        rows.append(enemy)
    return rows


def render_enemies(reg, fields):
    """Validate enemy report filters and emit canonical id-ordered records."""
    bad = require_keys(fields, ("mode",), ("type", "status", "minhp"))
    if bad:
        return [f"ERR {bad}"]
    kind = fields.get("type")
    status = fields.get("status")
    if kind is not None and not valid_kind(kind):
        return ["ERR TYPE"]
    if status is not None and not valid_status(status):
        return ["ERR TYPE"]
    minhp = 0
    if "minhp" in fields:
        minhp = decode_int(fields["minhp"])
        if minhp is None:
            return ["ERR TYPE"]
        if not 0 <= minhp <= 500:
            return ["ERR RANGE"]
    rows = selected_enemies(reg, kind, status, minhp)
    lines = []
    for enemy in rows:
        lines.append(
            f"ENEMY id={enemy.ident} type={enemy.kind} x={enemy.x} y={enemy.y} "
            f"hp={enemy.hp} maxhp={enemy.max_hp} status={enemy.status}"
        )
    return lines


def render_top(reg, fields):
    """Render up to ten living targets ordered by hp, class rank, then id."""
    bad = require_keys(fields, ("mode", "k"))
    if bad:
        return [f"ERR {bad}"]
    k = decode_int(fields["k"])
    if k is None:
        return ["ERR TYPE"]
    if not 1 <= k <= 10:
        return ["ERR RANGE"]
    rows = [e for e in reg.enemies.values() if e.status == ACTIVE]
    rows.sort(key=lambda e: (-e.hp, -ENEMY_TYPES[e.kind]["rank"], e.ident))
    lines = []
    for index, enemy in enumerate(rows[:k], 1):
        lines.append(f"TOP rank={index} id={enemy.ident} type={enemy.kind} hp={enemy.hp}")
    return lines
