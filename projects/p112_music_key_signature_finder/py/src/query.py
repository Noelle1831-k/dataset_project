"""Read-only collection scans and note predicates."""


def collect(store):
    """Return sessions in ascending identifier order."""
    ordered = []
    for ident in store.ids():
        session = store.get(ident)
        if session is not None:
            ordered.append(session)
    return ordered


def lookup(store, ident):
    """Find one session without copying its notes."""
    if ident <= 0:
        return None
    return store.get(ident)


def note_count(session):
    """Return the number of notes in a session."""
    if session is None:
        return 0
    return session.size()


def distinct_count(notes):
    """Count unique pitch classes using a small fixed-size set."""
    seen = [False] * 12
    total = 0
    if not notes:
        return 0
    for pitch in notes:
        if pitch < 0 or pitch > 11:
            continue
        if not seen[pitch]:
            seen[pitch] = True
            total += 1
    return total


def occurrences(notes, pitch):
    """Count how often a pitch class occurs in a note sequence."""
    total = 0
    for note in notes:
        if note == pitch:
            total += 1
    return total
