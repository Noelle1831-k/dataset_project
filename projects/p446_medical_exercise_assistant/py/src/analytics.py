"""Aggregate clinic statistics and compact report formatting."""

try:
    from . import query
    from . import ranking
except ImportError:
    import query
    import ranking


def average_score(store):
    """Floor-average adherence over every live prescription."""
    total = 0
    count = 0
    for bucket in store.prescriptions.values():
        for exercise_id, record in bucket.items():
            exercise = store.find_exercise(exercise_id)
            if exercise is None:
                continue
            _, _, _, score = ranking.metrics(record, exercise)
            total += score
            count += 1
    if count == 0:
        return 0
    return total // count


def stats_line(store):
    """Render one deterministic global statistics line."""
    return "STATS ex={} patients={} prescriptions={} sessions={} avg={}".format(
        len(store.exercises),
        store.patient_count(),
        query.prescription_count(store),
        store.session_count(),
        average_score(store),
    )
