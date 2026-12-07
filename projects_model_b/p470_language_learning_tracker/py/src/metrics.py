"""Integer statistics rollups and canonical output formatting."""
from domain import alert_for


def percentile90(values):
    """Compute a nearest-rank p90 without floating point."""
    if not values:
        return 0
    ordered = sorted(values)
    index = ((90 * len(ordered) + 99) // 100) - 1
    return ordered[max(0, min(index, len(ordered) - 1))]


def calculate(rows):
    """Build all aggregate counters for a selected cohort."""
    minutes = [row.minutes for row in rows]
    ordered = sorted(minutes)
    size = len(ordered)
    if size == 0:
        median = 0
    elif size % 2 == 1:
        median = ordered[size // 2]
    else:
        median = (ordered[size // 2 - 1] + ordered[size // 2]) // 2
    active = 0
    paused = 0
    total_minutes = 0
    sessions = 0
    vocab = 0
    grammar = 0
    for row in rows:
        if row.status == "active":
            active += 1
        else:
            paused += 1
        total_minutes += row.minutes
        sessions += row.sessions
        vocab += row.vocab
        grammar += row.grammar
    mean = total_minutes // size if size else 0
    return {
        "learners": size, "active": active, "paused": paused,
        "minutes": total_minutes, "sessions": sessions, "vocab": vocab,
        "grammar": grammar, "mean_minutes": mean, "median_minutes": median,
        "p90_minutes": percentile90(minutes),
    }


def render_detail(prefix, learner):
    """Render one canonical dashboard row."""
    return ("%s id=%s name=%s status=%s sessions=%d minutes=%d vocab=%d "
            "grammar=%d target=%d progress_bps=%d mastery_bps=%d alert=%s" % (
                prefix, learner.learner_id, learner.name, learner.status,
                learner.sessions, learner.minutes, learner.vocab, learner.grammar,
                learner.target, learner.progress_bps(), learner.mastery_bps(),
                alert_for(learner)))


def render_summary(stats):
    """Render the stable summary line used by all reports."""
    return ("SUMMARY learners=%d active=%d paused=%d minutes=%d sessions=%d "
            "vocab=%d grammar=%d mean_minutes=%d median_minutes=%d p90_minutes=%d" % (
                stats["learners"], stats["active"], stats["paused"], stats["minutes"],
                stats["sessions"], stats["vocab"], stats["grammar"],
                stats["mean_minutes"], stats["median_minutes"], stats["p90_minutes"]))


def render_rank(position, learner, metric, value):
    """Render one leaderboard entry."""
    return "RANK rank=%d id=%s metric=%s value=%d" % (
        position, learner.learner_id, metric, value)
