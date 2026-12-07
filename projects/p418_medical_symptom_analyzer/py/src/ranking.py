"""Integer Jaccard scoring and deterministic candidate ordering."""

MAX_CANDIDATES = 5


def overlap_count(left, right):
    """Count shared members using a direct scan, independent of set internals."""
    total = 0
    for item in left:
        if item in right:
            total += 1
    return total


def score_sets(case_symptoms, condition_symptoms):
    """Return non-negative overlap and floor-rounded match basis points."""
    overlap = overlap_count(case_symptoms, condition_symptoms)
    union_size = len(case_symptoms) + len(condition_symptoms) - overlap
    if overlap == 0 or union_size == 0:
        return 0, 0
    basis_points = (10000 * overlap) // union_size
    return overlap, basis_points


def rank_conditions(store, symptoms):
    """Rank candidates by score, severity, cost, then id, capped at five."""
    candidates = []
    for condition in store.conditions.values():
        overlap, score = score_sets(symptoms, condition.symptoms)
        if overlap == 0:
            continue
        candidates.append({"condition": condition, "match": score})
    candidates.sort(key=lambda entry: (
        -entry["match"],
        -entry["condition"].severity,
        entry["condition"].cost,
        entry["condition"].cond_id,
    ))
    return candidates[:MAX_CANDIDATES]
