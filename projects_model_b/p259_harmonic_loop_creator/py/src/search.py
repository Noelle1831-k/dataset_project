"""Predicate scans and deterministic ranking queries."""
from domain import event_line, loop_score


def filter_events(registry, quality, min_beats, max_beats):
    """Scan populated slots for an inclusive quality/beat predicate."""
    lines = []
    for loop in registry.all_loops():
        for slot in sorted(loop["chords"]):
            chord = loop["chords"][slot]
            if chord["quality"] == quality and min_beats <= chord["beats"] <= max_beats:
                lines.append(event_line(loop["id"], slot, chord))
    return lines if lines else ["NONE"]


def leaderboard(registry, limit):
    """Rank non-empty loops by score descending, then identifier ascending."""
    eligible = [loop for loop in registry.all_loops() if loop["chords"]]
    eligible.sort(key=lambda loop: (-loop_score(loop), loop["id"]))
    lines = []
    for rank, loop in enumerate(eligible[:limit], start=1):
        beats = sum(chord["beats"] for chord in loop["chords"].values())
        lines.append(
            "RANK {} {} score={} chords={} beats={}".format(
                rank, loop["id"], loop_score(loop), len(loop["chords"]), beats
            )
        )
    return lines if lines else ["NONE"]
