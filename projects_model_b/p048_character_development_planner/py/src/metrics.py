"""Integer statistical rollups and canonical output formatting."""

from domain import tier_of
from lexer import Fault, read_word, require_keys

REPORT_KEYS = ("ID",)


def mean_of(values):
    """Floor-divided arithmetic mean; zero for an empty sample."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_of(ordered):
    """Lower-median style middle with floor averaging for even samples."""
    if not ordered:
        return 0
    size = len(ordered)
    middle = size // 2
    if size % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile_of(ordered, pct):
    """Nearest-rank percentile using the documented integer index rule."""
    if not ordered:
        return 0
    index = ((len(ordered) - 1) * pct) // 100
    return ordered[index]


def outlier_count(values, mean):
    """Values more than twice the mean are reported as outliers."""
    total = 0
    for value in values:
        if value * 100 > mean * 200:
            total += 1
    return total


def summarize(values):
    """Bundle every scalar statistic used by the roster report."""
    ordered = sorted(values)
    mean = mean_of(ordered)
    return {
        "count": len(ordered),
        "mean": mean,
        "median": median_of(ordered),
        "p90": percentile_of(ordered, 90),
        "min": ordered[0] if ordered else 0,
        "max": ordered[-1] if ordered else 0,
        "outliers": outlier_count(ordered, mean),
    }


def render_filter(result):
    rows = result["rows"]
    lines = [f"OK FILTER n={len(rows)}"]
    for hero in rows:
        lines.append(
            f"ROW id={hero.cid} name={hero.name} role={hero.role} "
            f"lvl={hero.lvl} power={hero.power()}"
        )
    return lines


def render_leaderboard(result):
    ranked = result["ranked"]
    lines = [f"OK LEADERBOARD metric={result['metric']} n={len(ranked)}"]
    place = 1
    for cid, value in ranked:
        lines.append(f"RANK r={place} id={cid} value={value}")
        place += 1
    return lines


def render_character(hero):
    bonus = hero.lvl * 5 + hero.xp // 100
    weighted = hero.power() - bonus
    return [
        f"OK REPORT id={hero.cid}",
        f"CHAR name={hero.name} role={hero.role} lvl={hero.lvl} xp={hero.xp} "
        f"attr={hero.attr} skill={hero.skill} pool={hero.pool}",
        f"POWER total={hero.power()} weighted={weighted} bonus={bonus} "
        f"tier={tier_of(hero.power())}",
    ]


def render_roster(registry):
    heroes = registry.ordered()
    stats = summarize([hero.power() for hero in heroes])
    lines = [
        f"OK REPORT count={len(heroes)} mutations={registry.mutations}",
        f"STAT count={stats['count']} mean={stats['mean']} median={stats['median']} "
        f"p90={stats['p90']} min={stats['min']} max={stats['max']} "
        f"outliers={stats['outliers']}",
    ]
    for role in registry.roles_present():
        members = registry.members_of(role)
        power_sum = sum(hero.power() for hero in members)
        lines.append(f"ROLE role={role} n={len(members)} power_sum={power_sum}")
    return lines


def render_report(registry, fields):
    require_keys(fields, REPORT_KEYS)
    if "ID" in fields:
        cid = read_word(fields, "ID", 1, 8)
        return render_character(registry.get(cid))
    return render_roster(registry)
