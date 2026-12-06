"""Deterministic major/natural-minor key scoring and collection ranking."""

from parser import pitch_name
from query import collect

MAJOR_STEPS = [0, 2, 4, 5, 7, 9, 11]
MINOR_STEPS = [0, 2, 3, 5, 7, 8, 10]


def candidate_score(notes, tonic, mode):
    """Score one key candidate using membership, tonic and dominant weights."""
    steps = MAJOR_STEPS if mode == "major" else MINOR_STEPS
    scale = []
    for step in steps:
        scale.append((tonic + step) % 12)
    score = 0
    inside = 0
    for note in notes:
        matched = False
        for degree in scale:
            if note == degree:
                matched = True
                break
        if matched:
            score += 100
            inside += 1
        else:
            score -= 45
        if note == tonic:
            score += 30
        if note == (tonic + 7) % 12:
            score += 15
    if score <= 0:
        confidence = 0
    else:
        confidence = (score * 10000) // (130 * len(notes))
        if confidence > 10000:
            confidence = 10000
    return score, confidence, inside


def analyze(notes):
    """Choose the best of the 24 keys; iteration encodes deterministic ties."""
    best = None
    for tonic in range(12):
        for mode in ("major", "minor"):
            score, confidence, inside = candidate_score(notes, tonic, mode)
            if best is None or score > best["score"]:
                best = {
                    "tonic": tonic,
                    "mode": mode,
                    "score": score,
                    "confidence": confidence,
                    "inside": inside,
                    "notes": len(notes),
                }
    return best


def rank_collections(store, limit):
    """Return at most limit analyzed collections ordered by confidence."""
    ranked = []
    for session in collect(store):
        result = analyze(session.notes)
        result["id"] = session.ident
        ranked.append(result)
    ranked.sort(key=lambda item: (-item["confidence"], -item["score"], item["id"]))
    if limit < len(ranked):
        return ranked[:limit]
    return ranked


def format_key(result):
    """Format an analysis result as the FIND response body."""
    tonic = pitch_name(result["tonic"])
    return "%s %s %d %d %d/%d" % (
        tonic,
        result["mode"],
        result["confidence"],
        result["score"],
        result["inside"],
        result["notes"],
    )
