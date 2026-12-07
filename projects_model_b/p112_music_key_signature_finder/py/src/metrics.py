"""Integer key scoring, confidence normalization and aggregate statistics."""

from domain import PITCH_NAMES, Analysis, scale_for, signature_index


def key_token(tonic, mode):
    """Render a pitch class and mode as the canonical key field."""
    return PITCH_NAMES[tonic % 12] + ":" + mode


def _candidate_score(notes, tonic, mode):
    counts = [0] * 12
    for pc in notes:
        counts[pc] += 1
    intervals = scale_for(mode)
    third = 4 if mode == "major" else 3
    weights = [-4] * 12
    for degree in intervals:
        weights[(tonic + degree) % 12] = 2
    weights[tonic] = 6
    weights[(tonic + third) % 12] = 4
    weights[(tonic + 7) % 12] = 5
    raw = sum(counts[pc] * weights[pc] for pc in range(12))
    unique_degrees = sum(1 for degree in intervals if counts[(tonic + degree) % 12] > 0)
    last_bonus = 3 if notes[-1] == tonic else 0
    score = raw + unique_degrees * 2 + last_bonus
    denominator = 6 * len(notes) + 17
    confidence = max(0, min(10000, (score * 10000) // denominator))
    return Analysis(tonic, mode, score, confidence, signature_index(tonic, mode),
                    counts[tonic], unique_degrees)


def infer_key(notes):
    """Search all 24 diatonic keys and apply deterministic tie-breaking."""
    best = None
    for tonic in range(12):
        for mode in ("major", "minor"):
            candidate = _candidate_score(notes, tonic, mode)
            rank = (candidate.score, -abs(candidate.signature),
                    1 if mode == "major" else 0, -tonic)
            if best is None or rank > best[0]:
                best = (rank, candidate)
    return best[1]


def median(values):
    """Return an exact non-negative integer median."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile(values, percent):
    """Return a nearest-rank percentile using integer indices."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (percent * len(ordered) + 99) // 100 - 1
    index = max(0, min(len(ordered) - 1, index))
    return ordered[index]


def rollup(tracks):
    """Summarize confidence values for a filtered collection."""
    values = [track.confidence for track in tracks]
    if not values:
        return {"avg": 0, "median": 0, "p90": 0, "outliers": 0}
    average = sum(values) // len(values)
    outlier_count = 0
    for value in values:
        if value > average + 2500 or value < average - 2500:
            outlier_count += 1
    return {"avg": average, "median": median(values),
            "p90": percentile(values, 90), "outliers": outlier_count}
