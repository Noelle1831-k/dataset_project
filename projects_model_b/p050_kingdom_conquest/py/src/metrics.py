"""Statistical rollups and canonical REPORT formatting."""

import domain


def owned_rows(state):
    return [row for row in domain.WORLD if row[0] in state.owned]


def defense_stats(rows):
    """Compute floor mean, lower median, p90 and strict 2x-mean outlier count."""
    count = len(rows)
    if count == 0:
        return {"count": 0, "total": 0, "mean": 0, "median": 0, "p90": 0, "outliers": 0}
    values = sorted(row[2] for row in rows)
    total = sum(values)
    mean = total // count
    median = values[(count - 1) // 2]
    p90 = values[((count - 1) * 9) // 10]
    outliers = 0
    for value in values:
        if value > 2 * mean:
            outliers += 1
    return {
        "count": count, "total": total, "mean": mean, "median": median,
        "p90": p90, "outliers": outliers,
    }


def top_income_id(rows):
    """Province id with the largest income, smallest id on ties, 0 if none."""
    best_id = 0
    best_income = 0
    for row in sorted(rows, key=lambda item: item[0]):
        if best_id == 0 or row[3] > best_income:
            best_id, best_income = row[0], row[3]
    return best_id


def render_report(state):
    """Render the five canonical REPORT lines in fixed key order."""
    rows = owned_rows(state)
    stats = defense_stats(rows)
    top_id = top_income_id(rows)
    total_income = sum(row[3] for row in rows)
    lines = [
        "REPORT turn=%d gold=%d food=%d wood=%d pop=%d land=%d troops=%d owned=%d score=%d"
        % (state.turn, state.gold, state.food, state.wood, state.pop, state.land,
           domain.troop_total(state), len(rows), domain.score(state)),
        "REPORT ARMY inf=%d arc=%d cav=%d cap=%d"
        % (state.inf, state.arc, state.cav, domain.army_capacity(state)),
        "REPORT BUILD farm=%d market=%d lumber=%d barracks=%d"
        % (state.farm, state.market, state.lumber, state.barracks),
        "REPORT METRIC count=%d total_income=%d mean_def=%d median_def=%d p90_def=%d outliers=%d top_id=%d"
        % (stats["count"], total_income, stats["mean"], stats["median"],
           stats["p90"], stats["outliers"], top_id),
        "REPORT OPS wins=%d losses=%d marches=%d develops=%d steps=%d undos=%d"
        % (state.wins, state.losses, state.marches, state.develops,
           state.steps, state.undos),
    ]
    return lines
