"""Deterministic multi-key ranking of canvases by subject coverage."""

from parser import in_range, need_argc, parse_int
from query import coverage_bps, subject_mean


def rank_entries(store):
    """Build (ratio, id, subject) tuples sorted by ratio desc then id asc."""
    rows = []
    for image_id in store.order:
        image = store.images[image_id]
        subj = image.subject_count()
        ratio = coverage_bps(subj, len(image.pixels))
        rows.append((ratio, image_id, subj))
    rows.sort(key=lambda row: (-row[0], row[1]))
    return rows


def cmd_top(store, history, args):
    """Emit the leading K canvases under the ranking predicate."""
    need_argc(args, 1)
    limit = parse_int(args[0])
    in_range(limit, 1, 100)
    rows = rank_entries(store)
    shown = rows
    if limit < len(rows):
        shown = rows[:limit]
    lines = ["TOP " + str(len(shown))]
    rank = 1
    for ratio, image_id, subj in shown:
        lines.append(str(rank) + " " + image_id + " " + str(ratio) + " " + str(subj))
        rank += 1
    return lines


def best_subject_mean(store):
    """Mean subject tone of the top ranked canvas, or zero when empty."""
    rows = rank_entries(store)
    if not rows:
        return 0
    image = store.images[rows[0][1]]
    return subject_mean(image)
