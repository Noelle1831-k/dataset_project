"""Predicate filtering, multi-key ordering and top-K leaderboards."""

SORTS = ("score", "id", "name")


def matches(patient, status, plan, min_score, kind):
    """Apply every supplied predicate with short-circuit evaluation."""
    if status is not None and patient.status != status:
        return False
    if plan is not None and patient.plan != plan:
        return False
    if min_score is not None and patient.score() < min_score:
        return False
    if kind is not None:
        found = False
        for item in patient.milestones:
            if item.kind == kind:
                found = True
                break
        if not found:
            return False
    return True


def ordering(sort_key):
    """Return a deterministic sort tuple for the requested ordering."""
    if sort_key == "id":
        return lambda patient: (patient.pid,)
    if sort_key == "name":
        return lambda patient: (patient.name, patient.pid)
    return lambda patient: (-patient.score(), patient.pid)


def filter_patients(registry, status=None, plan=None, min_score=None, kind=None,
                    sort_key="score", limit=0):
    """Collect matching patients and order them by the requested key."""
    selected = []
    for patient in registry.scan():
        if matches(patient, status, plan, min_score, kind):
            selected.append(patient)
    selected.sort(key=ordering(sort_key))
    if limit and limit < len(selected):
        selected = selected[:limit]
    return selected


def leaderboard(registry, top_k):
    """Rank patients by score descending, breaking ties by ascending id."""
    ranked = []
    rows = sorted(registry.scan(), key=lambda patient: (-patient.score(), patient.pid))
    for position, patient in enumerate(rows):
        if position >= top_k:
            break
        ranked.append((position + 1, patient))
    return ranked


def best_score(registry):
    top = 0
    found = False
    for patient in registry.scan():
        value = patient.score()
        if not found or value > top:
            top = value
            found = True
    return top if found else 0


def count_matching_kind(registry, kind):
    total = 0
    for patient in registry.scan():
        for item in patient.milestones:
            if item.kind == kind:
                total += 1
    return total


def ids_with_status(registry, status):
    ids = []
    for patient in registry.scan():
        if patient.status == status:
            ids.append(patient.pid)
    return ids


def ranges(patients):
    """Return (min_score, max_score) over a selection, zero when empty."""
    if not patients:
        return (0, 0)
    low = patients[0].score()
    high = low
    for patient in patients[1:]:
        value = patient.score()
        if value < low:
            low = value
        if value > high:
            high = value
    return (low, high)
