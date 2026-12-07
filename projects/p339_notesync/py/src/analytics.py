"""Aggregate statistics over live notebook state, integer-only arithmetic."""

import query


def mean_rev(st):
    """Floor of the average revision, zero for an empty notebook."""
    values = query.revision_values(st)
    if len(values) == 0:
        return 0
    total = sum(values)
    return total // len(values)


def median_rev(st):
    """Lower median revision number (integer, no interpolation)."""
    values = query.revision_values(st)
    if len(values) == 0:
        return 0
    index = (len(values) - 1) // 2
    return values[index]


def dominant_tag(st):
    """Most frequent tag; lexicographically smallest tag wins ties."""
    counts = query.tag_counts(st)
    best_tag = "-"
    best_count = 0
    for tag in sorted(counts.keys()):
        count = counts[tag]
        if count > best_count:
            best_tag = tag
            best_count = count
    return best_tag


def total_revs(st):
    """Sum of revision counters of live notes."""
    total = 0
    for note in st.notes.values():
        total += note.rev
    return total


def handle_stats(st, argv):
    if len(argv) != 0:
        return ["ERR ARG"]
    live = st.live_count()
    out = []
    out.append("STATS notes %d" % live)
    out.append("STATS revs %d" % total_revs(st))
    out.append("STATS meanrev %d" % mean_rev(st))
    out.append("STATS medrev %d" % median_rev(st))
    out.append("STATS tag %s" % dominant_tag(st))
    out.append("STATS devices %d" % len(st.devices))
    out.append("STATS synced %d" % st.counters.get("synced", 0))
    out.append("STATS END")
    return out
