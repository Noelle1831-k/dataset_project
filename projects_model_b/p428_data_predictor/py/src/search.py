"""Neighbour ranking and reusable multi-key sort helpers."""

import domain


def manhattan(feats, row):
    """Distance between a query vector and one stored row."""
    total = 0
    for pos, value in enumerate(feats):
        total += abs(value - row.feats[pos])
    return total


def rank_neighbors(feats, rows, limit, exclude_index):
    """Order candidates by (distance, label, insertion index) and cut to limit."""
    candidates = []
    for row in rows:
        if row.index == exclude_index:
            continue
        candidates.append((manhattan(feats, row), row.label, row.index, row))
    candidates.sort(key=lambda item: (item[0], item[1], item[2]))
    return candidates[:max(0, limit)]


def by_error_then_id(datasets):
    """Leaderboard ordering, tie broken by identifier."""
    return sorted(datasets, key=lambda ds: (ds.mae_bp, ds.ident))


def best_row(rows):
    """Lowest label with insertion-index tie break, or None."""
    if not rows:
        return None
    return min(rows, key=lambda row: (row.label, row.index))


def matches_target(dataset, target):
    """Case-insensitive target predicate used by filters."""
    return dataset.target.lower() == target.lower()


def select_targets(datasets, target):
    """Filter datasets by target variable."""
    return [ds for ds in datasets if matches_target(ds, target)]


def clamp_window(items, limit):
    """Keep at most limit leading items without mutating the input."""
    if limit <= 0:
        return []
    return items[:limit]


def distance_sum(neighbors):
    """Summed distance of a ranked neighbour slice."""
    total = 0
    for item in neighbors:
        total += item[0]
    return total


def feature_bounds(rows):
    """Per-column min/max ranges, used by diagnostics."""
    if not rows:
        return []
    width = len(rows[0].feats)
    ranges = []
    for col in range(width):
        values = [row.feats[col] for row in rows]
        ranges.append((min(values), max(values)))
    return ranges


def labels_of(rows):
    """Extract labels in insertion order."""
    return [row.label for row in rows]


def validate_width(rows):
    """Check that every stored row shares one feature width."""
    if not rows:
        return True
    width = len(rows[0].feats)
    return all(len(row.feats) == width and 0 < width <= domain.MAX_FEATURES for row in rows)
