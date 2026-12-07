"""Aggregate integer statistics and report wording."""

from ranking import classify
from query import all_predictions, counts_by_genre, top_genre


def average(total, count):
    if count <= 0:
        return 0
    return total // count


def compute_stats(store):
    count = store.count()
    if count == 0:
        return {
            "count": 0, "avg_bpm": 0, "avg_energy": 0, "avg_acoustic": 0,
            "avg_valence": 0, "avg_duration": 0, "top_genre": "NONE",
            "top_count": 0, "avg_confidence": 0,
        }
    total_bpm = 0
    total_energy = 0
    total_acoustic = 0
    total_valence = 0
    total_duration = 0
    total_confidence = 0
    for item in all_predictions(store, classify):
        track = item["track"]
        total_bpm += track.bpm
        total_energy += track.energy
        total_acoustic += track.acoustic
        total_valence += track.valence
        total_duration += track.duration
        total_confidence += item["prediction"]["confidence"]
    genres = counts_by_genre(store, classify)
    top_name, top_count = top_genre(genres)
    return {
        "count": count,
        "avg_bpm": average(total_bpm, count),
        "avg_energy": average(total_energy, count),
        "avg_acoustic": average(total_acoustic, count),
        "avg_valence": average(total_valence, count),
        "avg_duration": average(total_duration, count),
        "top_genre": top_name,
        "top_count": top_count,
        "avg_confidence": average(total_confidence, count),
    }


def format_stats(stats):
    return "STATS {count} {avg_bpm} {avg_energy} {avg_acoustic} {avg_valence} " \
           "{avg_duration} {top_genre} {top_count} {avg_confidence}".format(**stats)
