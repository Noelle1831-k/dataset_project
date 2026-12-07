"""Predicate scans, stable multi-key sorting, and top-K rankings."""
from domain import luminance, hue


def top_colors(photo, limit):
    """Select colors by descending count, then canonical hex."""
    ordered = sorted(photo.colors.items(), key=lambda item: (-item[1], item[0]))
    return [{"hex": code, "count": count} for code, count in ordered[:limit]]


def filter_colors(photo, low, high, order, limit):
    """Return (matched_count, visible_rows) after a luminance predicate."""
    matched = []
    for code, count in photo.colors.items():
        value = luminance(code)
        if value < low or value > high:
            continue
        matched.append({"hex": code, "count": count, "lum": value,
                        "hue": hue(code)})
    if order == "count":
        matched.sort(key=lambda row: (-row["count"], row["hex"]))
    elif order == "lum":
        matched.sort(key=lambda row: (row["lum"], row["hue"], row["hex"]))
    elif order == "hue":
        matched.sort(key=lambda row: (row["hue"], row["lum"], row["hex"]))
    else:
        matched.sort(key=lambda row: row["hex"])
    return len(matched), matched[:limit]


def leaderboard(registry, limit):
    """Rank active photos by breadth, volume, then id."""
    rows = []
    for photo in registry.active():
        score = len(photo.colors) * 1000 + min(photo.total, 999999)
        rows.append({"id": photo.photo_id, "name": photo.name,
                     "unique": len(photo.colors), "total": photo.total,
                     "score": score})
    rows.sort(key=lambda row: (-row["unique"], -row["total"], row["id"]))
    return rows[:limit]
