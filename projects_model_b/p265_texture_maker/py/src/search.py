from domain import edge_error, checksum


def histogram(texture):
    """Count pixels in four canonical 64-level intensity bands."""
    bands = [0, 0, 0, 0]
    for value in texture.grid:
        bands[value // 64] += 1
    return bands


def metric_value(texture, metric):
    total = sum(texture.grid)
    if metric == "mean":
        return total * 100 // len(texture.grid)
    if metric == "max":
        return max(texture.grid)
    if metric == "edge":
        return edge_error(texture)
    if metric == "area":
        return texture.width * texture.height
    return checksum(texture)


def leaderboard(textures, metric, limit):
    """Sort by descending metric, then ascending identifier."""
    rows = [(metric_value(texture, metric), texture.ident) for texture in textures]
    rows.sort(key=lambda pair: (-pair[0], pair[1]))
    return rows[:limit]


def parse_metric(text, allowed):
    value = text.lower()
    return value if value in allowed else None
