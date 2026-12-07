"""Score algebra, statistical rollups and canonical output formatters."""
import domain


def score(layer):
    """Exact integer render score: density, tone and filter bonus."""
    density = layer.density()
    tone = layer.intensity
    bonus = (layer.filter_total * 3) // 2
    if bonus > domain.BONUS_CAP:
        bonus = domain.BONUS_CAP
    return (density * 3) // 4 + (tone * 2) // 5 + bonus


def aggregate(values):
    """Mean/median rollup with non-negative floor division."""
    count = len(values)
    if count == 0:
        return {"count": 0, "mean": 0, "median": 0}
    ordered = sorted(values)
    total = 0
    for value in ordered:
        total += value
    mean = total // count
    if count % 2 == 1:
        median = ordered[count // 2]
    else:
        median = (ordered[count // 2 - 1] + ordered[count // 2]) // 2
    return {"count": count, "mean": mean, "median": median}


def format_layer(layer):
    """Canonical INSPECT line, including derived score and lifecycle status."""
    return ("OK LAYER id=%s cols=%d rows=%d palette=%d strokes=%d intensity=%d "
            "filters=%d score=%d status=%s" % (layer.id, layer.cols, layer.rows,
            layer.palette, layer.strokes, layer.intensity, layer.filter_count,
            score(layer), layer.status))


def format_rank_line(position, layer, value):
    return "RANK %d id=%s score=%d" % (position, layer.id, value)


def format_rank_footer(stats):
    return "OK RANK count=%d mean=%d median=%d" % (stats["count"], stats["mean"], stats["median"])
