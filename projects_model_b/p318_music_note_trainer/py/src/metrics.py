"""Integer statistical rollups and canonical output line formatters."""

from domain import accuracy_bp, mode_label


def mean_value(samples):
    """Floor mean of a non-negative integer sample list."""
    if not samples:
        return 0
    total = 0
    for value in samples:
        total += value
    return total // len(samples)


def median_value(samples):
    """Middle sample, averaging the two middles with floor division."""
    if not samples:
        return 0
    ordered = sorted(samples)
    size = len(ordered)
    middle = size // 2
    if size % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def p90_value(samples):
    """Nearest-rank 90th percentile with an explicit index clamp."""
    if not samples:
        return 0
    ordered = sorted(samples)
    index = (9 * len(ordered) + 9) // 10 - 1
    if index < 0:
        index = 0
    if index >= len(ordered):
        index = len(ordered) - 1
    return ordered[index]


def inspect_line(exercise):
    """Full single-exercise state line."""
    return ("OK INSPECT eid=%s mode=%s level=%d seed=%d attempts=%d correct=%d "
            "accuracy_bp=%d streak=%d best_streak=%d latency_total=%d level_ups=%d "
            "status=ACTIVE" % (
                exercise.eid, mode_label(exercise.mode), exercise.level,
                exercise.seed, exercise.attempts, exercise.correct,
                accuracy_bp(exercise.correct, exercise.attempts),
                exercise.streak, exercise.best_streak,
                exercise.latency_total, exercise.level_ups))


def item_line(exercise):
    return ("ITEM eid=%s mode=%s level=%d attempts=%d accuracy_bp=%d" % (
        exercise.eid, mode_label(exercise.mode), exercise.level,
        exercise.attempts, accuracy_bp(exercise.correct, exercise.attempts)))


def rank_line(position, row):
    """Render one leaderboard row as (value, accuracy, attempts, eid)."""
    value, accuracy, attempts, eid = row
    return "RANK pos=%d eid=%s value=%d accuracy_bp=%d attempts=%d" % (
        position, eid, value, accuracy, attempts)


def report_line(registry):
    """Aggregate engine-wide statistics over the whole registry."""
    attempts = registry.total_attempts()
    correct = registry.total_correct()
    samples = list(registry.latencies)
    return ("OK REPORT exercises=%d attempts=%d correct=%d accuracy_bp=%d "
            "mean_latency=%d median_latency=%d p90_latency=%d" % (
                registry.count(), attempts, correct,
                accuracy_bp(correct, attempts), mean_value(samples),
                median_value(samples), p90_value(samples)))
