"""Deterministic scoreboard ordering."""

from query import filtered


def order_key(fighter):
    return (-fighter.score, -fighter.power, fighter.id)


def sort_pool(pool):
    pool.sort(key=order_key)
    return pool


def ranked(game, limit, role=None):
    pool = filtered(game, role)
    ordered = sort_pool(pool)
    return ordered[:limit]


def render(game, limit, role=None):
    rows = ranked(game, limit, role)
    lines = ["RANK " + str(len(rows))]
    position = 1
    for fighter in rows:
        line = str(position) + " " + str(fighter.id) + " " + fighter.role
        line += " " + str(fighter.score) + " " + str(fighter.hp)
        line += " " + str(fighter.ammo) + " " + str(fighter.power)
        lines.append(line)
        position += 1
    return "\n".join(lines)
