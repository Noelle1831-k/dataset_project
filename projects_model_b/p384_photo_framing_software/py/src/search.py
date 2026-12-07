"""Predicate filtering, multi-key ordering, and leaderboard projection."""

from domain import DomainError, sort_frame_ids


def _validate_ranges(clauses):
    """Reject crossed bounds before scanning the catalogue."""
    if clauses.get("min_width", 0) > clauses.get("max_width", 2000):
        raise DomainError("ARG")
    if clauses.get("min_score", 0) > clauses.get("max_score", 100000):
        raise DomainError("ARG")


def _matches(frame, clauses):
    """Evaluate all equality and range predicates for one frame."""
    if "style" in clauses and frame.style != clauses["style"]:
        return False
    if "effect" in clauses and frame.effect != clauses["effect"]:
        return False
    score = frame.score()
    if frame.width < clauses.get("min_width", 0) or frame.width > clauses.get("max_width", 2000):
        return False
    if score < clauses.get("min_score", 0) or score > clauses.get("max_score", 100000):
        return False
    return True


def filter_frames(frames, clauses):
    """Return filtered rows sorted by the requested deterministic key."""
    _validate_ranges(clauses)
    chosen = [frame for frame in frames if _matches(frame, clauses)]
    chosen = sort_frame_ids(chosen, clauses.get("sort", "score"))
    limit = clauses.get("limit")
    if limit is not None:
        chosen = chosen[:limit]
    lines = ["FILTER count=%d" % len(chosen)]
    lines.extend(frame.row() for frame in chosen)
    return "\n".join(lines)


def leaderboard(frames, limit):
    """Project the top-k score ordering, breaking ties by width and id."""
    chosen = sort_frame_ids(frames, "score")[:limit]
    lines = ["LEADERBOARD count=%d" % len(chosen)]
    for rank, frame in enumerate(chosen, 1):
        lines.append("%d %s score=%d width=%d" %
                     (rank, frame.frame_id, frame.score(), frame.width))
    return "\n".join(lines)
