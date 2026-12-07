"""Predicate scouting, range scanning, and ranked leaderboards."""
from domain import tier_for


def filter_roster(registry, minimum, wanted):
    """Return formatted matching ninjas ordered by score then id."""
    rows = []
    for ninja in registry.all():
        if ninja.score < minimum:
            continue
        if wanted != "ANY" and ninja.status != wanted:
            continue
        rows.append(ninja)
    rows.sort(key=lambda ninja: (-ninja.score, ninja.ident))
    lines = [f"OK FILTER count={len(rows)}"]
    for ninja in rows:
        lines.append(
            f"NINJA id={ninja.ident} name={ninja.name} score={ninja.score} hp={ninja.hp} "
            f"stamina={ninja.stamina} stealth={ninja.stealth} missions={ninja.missions} status={ninja.status}"
        )
    return lines


def leaderboard(registry, limit):
    """Return at most limit entries with deterministic multi-key ordering."""
    rows = sorted(registry.all(), key=lambda ninja: (-ninja.score, -ninja.missions, ninja.ident))
    rows = rows[:limit]
    lines = [f"OK RANK count={len(rows)}"]
    for index, ninja in enumerate(rows, 1):
        lines.append(
            f"RANK rank={index} id={ninja.ident} score={ninja.score} "
            f"missions={ninja.missions} tier={tier_for(ninja.score)}"
        )
    return lines
