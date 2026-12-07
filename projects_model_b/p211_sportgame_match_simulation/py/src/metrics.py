"""Statistical rollups and canonical output formatting for match reports."""

def accuracy_bp(stats):
    """Completed-pass ratio in basis points, floor division on non-negatives."""
    if stats["passes"] == 0:
        return 0
    return stats["completed"] * 10000 // stats["passes"]


def cards(stats):
    return "%d,%d" % (stats["yellow"], stats["red"])


def format_state(match):
    """One-line mutable state snapshot for the STATE command."""
    home = match.stats["home"]
    away = match.stats["away"]
    return (
        "STATE %s home=%s away=%s venue=%s weather=%s t=%d "
        "score=%d-%d shots=%d-%d goals=%d-%d cards=%s-%s" % (
            match.mid, match.home, match.away, match.venue, match.weather,
            match.tick, match.score["home"], match.score["away"],
            home["shots"], away["shots"], home["goals"], away["goals"],
            cards(home), cards(away),
        )
    )


def format_score(match):
    """Full statistical report line, accuracy expressed in basis points."""
    home = match.stats["home"]
    away = match.stats["away"]
    return (
        "SCORE %s score=%d-%d shots=%d-%d ontarget=%d-%d "
        "pass=%d/%d-%d/%d acc=%d-%d fouls=%d-%d cards=%s-%s" % (
            match.mid, match.score["home"], match.score["away"],
            home["shots"], away["shots"], home["ontarget"], away["ontarget"],
            home["completed"], home["passes"], away["completed"], away["passes"],
            accuracy_bp(home), accuracy_bp(away),
            home["fouls"], away["fouls"], cards(home), cards(away),
        )
    )


def mean_goals(matches):
    """Mean combined goals per fixture using non-negative floor division."""
    if not matches:
        return 0
    total = 0
    for match in matches:
        total += match.score["home"] + match.score["away"]
    return total // (2 * len(matches))


def median_shots(matches):
    """Median combined shot volume across fixtures."""
    values = []
    for match in matches:
        values.append(match.stats["home"]["shots"] + match.stats["away"]["shots"])
    if not values:
        return 0
    values.sort()
    return values[len(values) // 2]


def percentile_90(matches):
    """Nearest-rank 90th percentile of combined shot volumes."""
    values = sorted(
        match.stats["home"]["shots"] + match.stats["away"]["shots"]
        for match in matches
    )
    if not values:
        return 0
    index = (9 * len(values) - 1) // 10
    return values[max(0, min(index, len(values) - 1))]


def summary_line(total_matches, journal):
    """Footer used by the shutdown path; keeps counters visible."""
    return "SUMMARY matches=%d checkpoints=%d undos=%d" % (
        total_matches, journal.total_checkpoints(), journal.total_undos(),
    )
