"""Integer statistics, ranking helpers, and canonical output rows."""

from domain import FlowError, score_note


def lower_median(values):
    """Return the lower median of an already sorted, non-empty list."""
    return values[(len(values) - 1) // 2]


def nearest_p90(values):
    """Nearest-rank 90th percentile using floor-safe integer arithmetic."""
    ordered = sorted(values)
    if not ordered:
        return 0
    rank = (9 * len(ordered) + 9) // 10
    return ordered[rank - 1]


def summarize(notes):
    """Compute the four fixed summary values over a note collection."""
    if not notes:
        return 0, 0, 0, 0
    words = sorted(note.words for note in notes)
    total = sum(words)
    return len(notes), total // len(notes), lower_median(words), nearest_p90(words)


def score_for(registry, note):
    """Return score and degree counters for an active note."""
    outgoing, incoming = registry.degrees(note.ident)
    return score_note(note, outgoing, incoming), outgoing, incoming


def note_row(registry, note):
    """Format one stable NOTE output row."""
    score, outgoing, incoming = score_for(registry, note)
    return ("NOTE id={} title={} color={} priority={} words={} score={} out={} in={}"
            .format(note.ident, note.title, note.color, note.priority,
                    note.words, score, outgoing, incoming))


def inspect_note(registry, ident):
    """Render a note with its score rank and integer word percentile."""
    note = registry.get_active(ident)
    if note is None:
        raise FlowError("NOT_FOUND")
    active = registry.active_notes()
    ranked = sorted(active, key=lambda item: (-score_for(registry, item)[0], item.ident))
    rank = 1
    for index, item in enumerate(ranked):
        if item.ident == ident:
            rank = index + 1
            break
    words = sorted(item.words for item in active)
    less_or_equal = 0
    for value in words:
        if value <= note.words:
            less_or_equal += 1
    percent = less_or_equal * 100 // len(active)
    score, outgoing, incoming = score_for(registry, note)
    return ("OK INSPECT id={} title={} color={} priority={} words={} score={} out={} in={} rank={} pct={} "
            .format(ident, note.title, note.color, note.priority, note.words,
                    score, outgoing, incoming, rank, percent).strip())
