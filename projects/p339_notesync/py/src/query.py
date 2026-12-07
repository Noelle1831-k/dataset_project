"""Filtering predicates, ordered scans and tag tallies shared by rank/stats."""


def match_tag(note, tag):
    """Wildcard '*' matches every live note; otherwise the tag must be exact."""
    if tag == "*":
        return True
    return note.tag == tag


def filter_notes(st, tag):
    """Live notes matching the tag filter, ordered by ascending id."""
    picked = []
    for nid in st.notes:
        note = st.notes[nid]
        if match_tag(note, tag):
            picked.append(note)
    picked.sort(key=lambda note: note.id)
    return picked


def live_notes(st):
    """All live notes in stable ascending-id order."""
    return filter_notes(st, "*")


def tag_counts(st):
    """Histogram of live tags."""
    counts = {}
    for note in st.notes.values():
        counts[note.tag] = counts.get(note.tag, 0) + 1
    return counts


def revision_values(st):
    """Ascending list of live revision numbers."""
    values = [note.rev for note in st.notes.values()]
    values.sort()
    return values


def pending_for_device(st, cursor):
    """Notes stamped after the device cursor, in (mod_seq, id) order."""
    ready = []
    for note in st.notes.values():
        if note.mod_seq > cursor:
            ready.append(note)
    ready.sort(key=lambda note: (note.mod_seq, note.id))
    return ready
