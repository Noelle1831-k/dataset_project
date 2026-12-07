"""Deterministic multi-key scoring and top-k ranking."""

from store import YIELD


def building_base(kind):
    """Static value of one level before the level multiplier is applied."""
    out = YIELD[kind]
    value = 2 * out[0] + 2 * out[1] + 2 * out[2] + 5 * out[3] + 3 * out[4] + 4 * out[5]
    return value


def score_building(building):
    base = building_base(building.kind)
    return base * building.level + 3 * building.level * building.level


def ranked(kingdom):
    """Score descending, then name ascending, computed without mutation."""
    rows = sorted(
        kingdom.buildings,
        key=lambda item: (-score_building(item), item.name),
    )
    return rows


def rank_lines(kingdom, limit, scorer):
    rows = ranked(kingdom)
    shown = []
    position = 1
    for row in rows:
        if position > limit:
            break
        shown.append(
            f"RANK {position} {row.name} {row.kind} L{row.level} score={scorer(row)}"
        )
        position += 1
    shown.append(f"END shown={len(shown)} total={len(rows)}")
    return shown


def kingdom_score(kingdom, scorer):
    total = (
        kingdom.gold
        + 2 * kingdom.food
        + 2 * kingdom.stone
        + 10 * kingdom.prestige
        + 4 * kingdom.defense
        + 3 * kingdom.army
    )
    for building in kingdom.buildings:
        total += scorer(building)
    return total
