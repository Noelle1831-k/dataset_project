"""Integer adherence metrics and deterministic patient leaderboards."""

try:
    from . import query
except ImportError:
    import query


def capped_percent(numerator, denominator):
    """Return a floor percentage capped at 100."""
    if denominator <= 0:
        return 0
    value = numerator * 100
    if value >= denominator * 100:
        return 100
    return value // denominator


def metrics(record, exercise):
    """Compute completion, form, duration, and weighted adherence."""
    sessions = record["sessions"]
    completion = capped_percent(sessions, record["weekly_target"])
    form = 0
    duration = 0
    if sessions > 0:
        form = capped_percent(record["total_reps"], sessions * exercise["target_reps"])
        duration = capped_percent(
            record["total_minutes"], sessions * exercise["target_minutes"]
        )
    score = (completion * 50 + form * 30 + duration * 20) // 100
    return completion, form, duration, score


def rank_patient(store, patient):
    """Build sorted rank lines or return an appropriate error code."""
    if not query.patient_exists(store, patient):
        return "ERR NO_PATIENT", []
    candidates = []
    for exercise_id, record in store.patient_prescriptions(patient).items():
        exercise = store.find_exercise(exercise_id)
        if exercise is None:
            continue
        completion, form, duration, score = metrics(record, exercise)
        candidates.append({
            "exercise_id": exercise_id,
            "name": exercise["name"],
            "score": score,
            "completion": completion,
            "form": form,
            "duration": duration,
        })
    if len(candidates) == 0:
        return "ERR NO_PRESCRIPTIONS", []
    candidates.sort(key=lambda item: (
        -item["score"], -item["completion"], -item["form"], item["exercise_id"]
    ))
    lines = []
    position = 1
    for item in candidates:
        lines.append("RANK {} {} {} {} {} {} {}".format(
            position,
            item["exercise_id"],
            item["name"],
            item["score"],
            item["completion"],
            item["form"],
            item["duration"],
        ))
        position += 1
    return None, lines
