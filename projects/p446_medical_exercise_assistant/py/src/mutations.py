"""Create, update, delete, prescribe, and logging state transitions."""

try:
    from . import history
except ImportError:
    import history


def add_exercise(store, record):
    """Insert a new exercise after checking identifier uniqueness."""
    if store.find_exercise(record["id"]) is not None:
        return "ERR EXISTS"
    history.capture(store, "ADD")
    store.insert_exercise(record)
    return "OK ADD {}".format(record["id"])


def update_exercise(store, exercise_id, difficulty, reps, minutes):
    """Change only the numeric prescription targets of an exercise."""
    exercise = store.find_exercise(exercise_id)
    if exercise is None:
        return "ERR NOT_FOUND"
    history.capture(store, "UPDATE")
    exercise["difficulty"] = difficulty
    exercise["target_reps"] = reps
    exercise["target_minutes"] = minutes
    return "OK UPDATE {}".format(exercise_id)


def delete_exercise(store, exercise_id):
    """Delete an exercise and cascade removal of related prescriptions."""
    if store.find_exercise(exercise_id) is None:
        return "ERR NOT_FOUND"
    history.capture(store, "DELETE")
    removed = 0
    patients = list(store.prescriptions.keys())
    for patient in patients:
        if store.remove_prescription(patient, exercise_id) is not None:
            removed += 1
    store.remove_exercise(exercise_id)
    return "OK DELETE {} {}".format(exercise_id, removed)


def prescribe(store, patient, exercise_id, weekly_target):
    """Assign one exercise to a patient with a weekly session target."""
    if store.find_exercise(exercise_id) is None:
        return "ERR NOT_FOUND"
    if store.find_prescription(patient, exercise_id) is not None:
        return "ERR DUPLICATE"
    history.capture(store, "PRESCRIBE")
    record = {
        "exercise_id": exercise_id,
        "weekly_target": weekly_target,
        "sessions": 0,
        "total_reps": 0,
        "total_minutes": 0,
    }
    store.insert_prescription(patient, record)
    return "OK PRESCRIBE {} {}".format(patient, exercise_id)


def log_session(store, patient, exercise_id, reps, minutes):
    """Accumulate one completed session into its prescription totals."""
    record = store.find_prescription(patient, exercise_id)
    if record is None:
        return "ERR NOT_FOUND"
    history.capture(store, "LOG")
    record["sessions"] += 1
    record["total_reps"] += reps
    record["total_minutes"] += minutes
    return "OK LOG {} {}".format(patient, exercise_id)
