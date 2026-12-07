"""Predicate scans, pairwise matrix construction, and top-K ranking."""
import metrics

def compare(registry, left_id, right_id, metric):
    """Compare two live datasets, or return None when either is absent."""
    left = registry.get(left_id)
    right = registry.get(right_id)
    if left is None or right is None:
        return None
    return metrics.similarity(left, right, metric)

def ranked_rows(registry, target_id, metric, low=0, high=10000, limit=None):
    """Score every other dataset and order by score desc, then id asc."""
    target = registry.get(target_id)
    if target is None:
        return None
    rows = []
    for name in registry.ids():
        if name == target_id:
            continue
        score = metrics.similarity(target, registry.get(name), metric)
        if low <= score <= high:
            rows.append((name, score))
    rows.sort(key=lambda item: (-item[1], item[0]))
    if limit is not None:
        return rows[:limit]
    return rows

def leaderboard(registry, target_id, metric, limit):
    return ranked_rows(registry, target_id, metric, 0, 10000, limit)

def filter_range(registry, target_id, metric, low, high):
    return ranked_rows(registry, target_id, metric, low, high, None)

def matrix_rows(registry, metric):
    """Return sorted ids and one aligned score row per dataset."""
    ids = registry.ids()
    rows = []
    for left_id in ids:
        left = registry.get(left_id)
        scores = []
        for right_id in ids:
            right = registry.get(right_id)
            scores.append(metrics.similarity(left, right, metric))
        rows.append((left_id, scores))
    return ids, rows
