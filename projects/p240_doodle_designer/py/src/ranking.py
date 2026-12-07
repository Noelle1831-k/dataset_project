"""Deterministic ink ranking with stable identifier tie-breaking."""


def ranking_key(stroke):
    return (-stroke.ink, stroke.id)


def ranked_strokes(doodle):
    ordered = list(doodle.strokes)
    ordered.sort(key=ranking_key)
    return ordered


def rank_line(position, stroke):
    return f"RANK {position} {stroke.id} {stroke.ink}"


def rank_limit(doodle, limit):
    available = len(doodle.strokes)
    return limit if limit < available else available


def rank_view(doodle, limit):
    ordered = ranked_strokes(doodle)
    actual = rank_limit(doodle, limit)
    lines = [f"TOP {limit} {actual}"]
    index = 0
    while index < actual:
        stroke = ordered[index]
        lines.append(rank_line(index + 1, stroke))
        index += 1
    return lines
