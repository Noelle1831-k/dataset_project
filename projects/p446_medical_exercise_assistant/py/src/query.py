"""Predicate filtering, range scans, and stable exercise listing."""


def matching_exercises(store, condition=None):
    """Collect exercises for a condition and sort by name then id."""
    selected = []
    for exercise in store.exercises.values():
        if condition is None or exercise["condition"] == condition:
            selected.append(exercise)
    selected.sort(key=lambda item: (item["name"], item["id"]))
    return selected


def format_exercise(exercise):
    """Render one library listing line."""
    return "EX {} {} {} {} {} {}".format(
        exercise["id"],
        exercise["name"],
        exercise["condition"],
        exercise["difficulty"],
        exercise["target_reps"],
        exercise["target_minutes"],
    )


def list_exercises(store, condition=None):
    """Produce all display lines for LIST, possibly filtered."""
    lines = []
    for exercise in matching_exercises(store, condition):
        lines.append(format_exercise(exercise))
    return lines


def prescription_count(store):
    """Count active links across all patients."""
    total = 0
    for bucket in store.prescriptions.values():
        total += len(bucket)
    return total


def patient_exists(store, patient):
    """Check whether a patient owns any surviving prescription."""
    bucket = store.prescriptions.get(patient)
    return bucket is not None and len(bucket) > 0
