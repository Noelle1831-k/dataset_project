"""Integer statistical rollups and canonical output formatting."""


def lower_median(values):
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def nearest_rank_p90(values):
    if not values:
        return 0
    ordered = sorted(values)
    rank = (9 * len(ordered) + 9) // 10
    return ordered[rank - 1]


def summary(notes, deleted):
    """Build floor-mean, lower-median and nearest-rank p90 statistics."""
    values = [note.words for note in notes]
    total = 0
    for value in values:
        total += value
    count = len(values)
    mean = total // count if count else 0
    return {
        "active": count,
        "deleted": deleted,
        "owners": len({note.owner for note in notes}),
        "total_words": total,
        "mean": mean,
        "median": lower_median(values),
        "p90": nearest_rank_p90(values),
    }


def format_stats(notes, deleted):
    data = summary(notes, deleted)
    return ("STATS active=%d deleted=%d owners=%d total_words=%d "
            "mean=%d median=%d p90=%d" % (
                data["active"], data["deleted"], data["owners"],
                data["total_words"], data["mean"], data["median"], data["p90"]))


def format_note(note):
    return ("NOTE id=%s owner=%s tag=%s words=%d version=%d "
            "collaborators=%s status=%s" % (
                note.note_id, note.owner, note.tag, note.words, note.version,
                note.collaborators_text(), note.status))


def format_history(revision):
    return ("HISTORY version=%d words=%d tag=%s owner=%s actor=%s action=%s" % (
        revision.version, revision.words, revision.tag, revision.owner,
        revision.actor, revision.action))


def format_filter(count):
    return "FILTER count=%d" % count


def format_ranks(rows, limit):
    lines = []
    for index, row in enumerate(rows[:limit], 1):
        lines.append("RANK rank=%d owner=%s notes=%d words=%d" % (
            index, row["owner"], row["notes"], row["words"]))
    return lines
