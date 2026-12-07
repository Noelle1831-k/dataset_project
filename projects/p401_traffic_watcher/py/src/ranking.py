"""Deterministic multi-key ranking for traffic segments."""

from query import select_segments


def rank_segments(segments):
    if len(segments) < 2:
        return list(segments)
    ranked = sorted(segments, key=lambda item: (-item.score, item.sid))
    return ranked


def top_segments(store, limit, wanted):
    candidates = select_segments(store, wanted)
    ranked = rank_segments(candidates)
    if limit < len(ranked):
        return ranked[:limit]
    return ranked


def rank_line(position, segment):
    incidents = segment.incidents
    line = "RANK %d %s %d %s %d %d" % (position, segment.sid, segment.score,
                                       segment.status, segment.delay,
                                       incidents)
    return line


def build_rank_lines(segments):
    lines = []
    position = 1
    for segment in segments:
        lines.append(rank_line(position, segment))
        position += 1
    return lines
