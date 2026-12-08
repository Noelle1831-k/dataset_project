"""Predicate filtering, multi-key ordering, and top-K ranking helpers."""

FIELDS = ("exposure", "width", "height", "rotation", "overlap", "tint")


def field_value(frame, name):
    """Read one numeric frame attribute by canonical field name."""
    return getattr(frame, name)


def filter_frames(frames, field, low, high, sort_field, descending, limit):
    """Select frames inside an inclusive range and order them deterministically."""
    matched = [frame for frame in frames if low <= field_value(frame, field) <= high]
    matched.sort(key=lambda frame: frame.fid)
    matched.sort(key=lambda frame: field_value(frame, sort_field), reverse=descending)
    if limit > 0 and len(matched) > limit:
        matched = matched[:limit]
    return matched


def ranking(projects):
    """Leaderboard order: quality desc, pixels desc, id asc."""
    return sorted(projects, key=lambda project: (-project.quality, -project.pixels, project.pid))


def rank_of(projects, pid):
    """One-based rank of a plan, or zero when absent."""
    for index, project in enumerate(ranking(projects)):
        if project.pid == pid:
            return index + 1
    return 0


def best_project(projects):
    """Highest ranked plan or `None`."""
    if not projects:
        return None
    return ranking(projects)[0]
