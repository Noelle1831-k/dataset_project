"""Deterministic nearest-profile genre classifier and top-K ordering."""

from query import matching

PROFILES = {
    "classical": (90, 25, 90, 45),
    "electronic": (128, 80, 10, 65),
    "jazz": (120, 45, 75, 55),
    "pop": (118, 70, 30, 75),
    "rock": (140, 85, 20, 60),
}


def distance_to(track, profile):
    bpm_gap = abs(track.bpm - profile[0])
    energy_gap = abs(track.energy - profile[1])
    acoustic_gap = abs(track.acoustic - profile[2])
    valence_gap = abs(track.valence - profile[3])
    return bpm_gap * 20 + energy_gap * 15 + acoustic_gap * 10 + valence_gap * 10


def classify(track):
    best_genre = "classical"
    best_score = -1
    scores = {}
    for genre in sorted(PROFILES):
        score = 10000 - distance_to(track, PROFILES[genre])
        scores[genre] = score
        if score > best_score:
            best_score = score
            best_genre = genre
    runner = -1
    for genre in sorted(PROFILES):
        if genre == best_genre:
            continue
        if scores[genre] > runner:
            runner = scores[genre]
    return {
        "genre": best_genre,
        "confidence": best_score,
        "runner": runner,
        "margin": best_score - runner,
    }


def ranked(store, genre_filter, limit):
    candidates = matching(store, genre_filter, classify)
    candidates.sort(key=lambda item: (
        -item["prediction"]["confidence"],
        -item["track"].energy,
        item["track"].id,
    ))
    if len(candidates) > limit:
        candidates = candidates[:limit]
    return candidates
