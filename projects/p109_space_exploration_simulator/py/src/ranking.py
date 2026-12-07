"""Deterministic multi-key ranking for ships and colonies."""

import store


def colony_income(game, colony):
    """Credits produced by one colony during a tick."""
    row = store.planet(colony["pid"])
    return row[4] * colony["pop"] // 100


def ship_sort_key(game, ship):
    """Primary: attack power descending. Secondary: ship id ascending."""
    return (-store.power(game, ship), ship["id"])


def rank_ships(game, ships):
    """Sort a ship collection with the canonical two-key ordering."""
    return sorted(ships, key=lambda ship: ship_sort_key(game, ship))


def top_ships(game, ships, limit):
    """Return at most `limit` highest-ranked ships."""
    ordered = rank_ships(game, ships)
    if limit >= len(ordered):
        return ordered
    return ordered[:limit]


def colony_sort_key(game, colony):
    """Primary: income descending. Secondary: planet id ascending."""
    return (-colony_income(game, colony), colony["pid"])


def rank_colonies(game, colonies):
    """Sort colonies by income, breaking ties on planet id."""
    return sorted(colonies, key=lambda colony: colony_sort_key(game, colony))


def tech_rows(game):
    """Tech table rows ordered by tech id with cumulative bonus values."""
    rows = []
    for tid in range(1, len(store.TECHS) + 1):
        row = store.TECHS[tid - 1]
        level = store.tech_level(game, tid)
        rows.append((tid, row[0], level, level * row[2]))
    return rows
