"""Predicate filtering, nearest-centroid scans, and class ranking."""

from domain import centroid_of, squared_distance


def nearest_centroid(model, x, y):
    """Find the closest centroid; ties resolve to the smallest label."""
    best_label = None
    best_distance = 0
    for label in sorted(model):
        cx, cy = model[label]
        distance = squared_distance(x, y, cx, cy)
        if best_label is None or distance < best_distance:
            best_label = label
            best_distance = distance
    return best_label, best_distance


def filter_by_label(samples, label):
    """Predicate filter returning only samples of one class."""
    return [item for item in samples if item.label == label]


def scan_spread(samples, label, centroid):
    """Range-scan class members and accumulate squared distances."""
    total = 0
    count = 0
    for item in samples:
        if item.label != label:
            continue
        total += squared_distance(item.x, item.y, centroid[0], centroid[1])
        count += 1
    return total, count


def rank_classes(samples, model, limit, min_count):
    """Rank trained classes by count descending, then label ascending."""
    rows = []
    for label in sorted(model):
        members = filter_by_label(samples, label)
        count = len(members)
        if count < min_count:
            continue
        spread, _ = scan_spread(samples, label, model[label])
        rows.append({
            "label": label,
            "count": count,
            "cx": model[label][0],
            "cy": model[label][1],
            "spread": spread,
        })
    rows.sort(key=lambda row: (-row["count"], row["label"]))
    return rows[:limit]


def class_members(samples, model):
    """Group samples by labels present in the trained model."""
    grouped = {}
    for label in sorted(model):
        grouped[label] = filter_by_label(samples, label)
    return grouped


def rebuild_model(samples):
    """Create centroids from classes represented in the data."""
    grouped = {}
    for item in samples:
        grouped.setdefault(item.label, []).append(item)
    model = {}
    for label in sorted(grouped):
        model[label] = centroid_of(grouped[label])
    return model
