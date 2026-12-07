"""Statistical rollups and canonical report formatting."""

import domain


def score_values(heroes):
    """Extract the integer score vector."""
    vals = []
    for hero in heroes:
        vals.append(hero.score)
    return vals


def mean_of(vals):
    """Integer floor mean; empty vector yields 0."""
    if len(vals) == 0:
        return 0
    total = 0
    for value in vals:
        total += value
    return total // len(vals)


def median_of(vals):
    """Lower-middle median for an even count (no float ties)."""
    if len(vals) == 0:
        return 0
    ordered = sorted(vals)
    return ordered[(len(ordered) - 1) // 2]


def p90_of(vals):
    """Nearest-rank 90th percentile computed with integer arithmetic only."""
    if len(vals) == 0:
        return 0
    ordered = sorted(vals)
    rank = (9 * len(ordered) + 9) // 10
    if rank < 1:
        rank = 1
    if rank > len(ordered):
        rank = len(ordered)
    return ordered[rank - 1]


def outlier_count(vals):
    """Count values strictly above twice the floor mean."""
    if len(vals) == 0:
        return 0
    threshold = mean_of(vals) * 2
    count = 0
    for value in vals:
        if value > threshold:
            count += 1
    return count


def render_state(repo, seq):
    """REPORT mode=state: header plus one HERO line per adventurer."""
    lines = ["OK REPORT mode=state heroes=%d depth_max=%d seq=%d"
             % (repo.count(), repo.depth, seq)]
    for hero in repo.all():
        lines.append(domain.hero_line(hero))
    return lines


def render_count(repo, seq):
    """REPORT mode=count: aggregate counters only."""
    return ["OK REPORT mode=count heroes=%d total_gold=%d depth_max=%d seq=%d"
            % (repo.count(), repo.total_gold(), repo.depth, seq)]


def render_stats(repo):
    """REPORT mode=stats: distribution summary over hero scores."""
    vals = score_values(repo.all())
    peak = 0
    if len(vals) > 0:
        peak = max(vals)
    return ["OK REPORT mode=stats n=%d mean=%d median=%d p90=%d max=%d outliers=%d"
            % (len(vals), mean_of(vals), median_of(vals), p90_of(vals),
               peak, outlier_count(vals))]
