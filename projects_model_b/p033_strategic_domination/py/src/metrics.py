"""Statistical rollups and canonical output formatting."""
from domain import score_of, status_of


def render_row(item):
    """Render one territory in the stable row protocol."""
    return (f"ROW id={item.tid} faction={item.faction} terrain={item.terrain} "
            f"troops={item.troops} supply={item.supply} intel={item.intel} "
            f"score={score_of(item)} status={status_of(item)}")


def render_territory(item):
    """Render the inspect projection of one territory."""
    return (f"TERRITORY id={item.tid} faction={item.faction} terrain={item.terrain} "
            f"troops={item.troops} supply={item.supply} intel={item.intel} "
            f"score={score_of(item)} status={status_of(item)}")


def render_rank(position, item):
    """Render one leaderboard position."""
    return f"RANK pos={position} id={item.tid} faction={item.faction} score={score_of(item)}"


def stats_line(items):
    """Compute floor averages, lower median, p90, and faction leader."""
    count = len(items)
    if count == 0:
        return ("STATS count=0 factions=0 total_troops=0 total_supply=0 "
                "total_intel=0 avg_score=0 median_score=0 p90_score=0 top_faction=none")
    scores = sorted(score_of(item) for item in items)
    total_troops = sum(item.troops for item in items)
    total_supply = sum(item.supply for item in items)
    total_intel = sum(item.intel for item in items)
    total_score = sum(scores)
    avg = total_score // count
    median = scores[(count - 1) // 2]
    p90 = scores[((count - 1) * 9) // 10]
    faction_totals = {}
    for item in items:
        faction_totals[item.faction] = faction_totals.get(item.faction, 0) + score_of(item)
    top = min(faction_totals, key=lambda name: (-faction_totals[name], name))
    return (f"STATS count={count} factions={len(faction_totals)} "
            f"total_troops={total_troops} total_supply={total_supply} "
            f"total_intel={total_intel} avg_score={avg} median_score={median} "
            f"p90_score={p90} top_faction={top}")
