"""Aggregate notebook statistics with exact integer arithmetic."""

from parser import LANGS


def score_median(notes):
    if not notes:
        return 0
    values = sorted(note.score for note in notes)
    middle = len(values) // 2
    if len(values) % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def summarize(store):
    notes = store.ordered()
    total = len(notes)
    total_lines = sum(note.lines for note in notes)
    total_score = sum(note.score for note in notes)
    average = total_score // total if total else 0
    median = score_median(notes)
    maximum = max((note.score for note in notes), default=0)
    minimum = min((note.score for note in notes), default=0)
    counts = store.language_counts()
    first = (f"OK STATS {total} {total_lines} {average} "
             f"{median} {maximum} {minimum}")
    second = "LANGS " + " ".join(str(counts[lang]) for lang in LANGS)
    return first + "\n" + second
