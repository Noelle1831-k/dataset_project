"""Statistical rollups and canonical output formatters."""
from lexer import CliError


def format_element(entry):
    """Render one element as a canonical key/value line."""
    return (
        "ELEM id={} kind={} x={} y={} w={} h={} layer={} style={} label={} area={}"
    ).format(entry.id, entry.kind, entry.x, entry.y, entry.w, entry.h,
             entry.layer, entry.style, entry.label, entry.area())


def compute_stats(registry, grid):
    """Return the complete deterministic STATS report as output lines."""
    items = registry.all_items()
    areas = sorted(entry.area() for entry in items)
    total = sum(areas)
    lines = ["COUNT total={} capacity={}".format(len(items), grid.capacity())]
    if not areas:
        lines.append("AREA total=0 mean=0 median=0 p90=0")
    else:
        lines.append("AREA total={} mean={} median={} p90={}".format(
            total, total // len(areas), _median(areas), _percentile(areas, 90)))
    counts = registry.kind_counts()
    lines.append("KIND " + " ".join("{}={}".format(kind, counts[kind])
                                    for kind in ("shape", "icon", "image", "label")))
    for layer, count in sorted(registry.layer_counts().items()):
        lines.append("LAYER layer={} count={}".format(layer, count))
    lines.append("GRID cols={} rows={} cell={} gap={}".format(
        grid.cols, grid.rows, grid.cell, grid.gap))
    ranked = sorted(items, key=lambda entry: (-entry.area(), entry.id))[:5]
    for rank, entry in enumerate(ranked, 1):
        lines.append("TOP rank={} id={} area={}".format(rank, entry.id, entry.area()))
    return lines


def _median(areas):
    """Return the integer median, flooring an even count's average."""
    middle = len(areas) // 2
    if len(areas) % 2 == 1:
        return areas[middle]
    return (areas[middle - 1] + areas[middle]) // 2


def _percentile(areas, percent):
    """Return a nearest-rank percentile from pre-sorted non-negative values."""
    index = (percent * len(areas) + 99) // 100 - 1
    if index < 0:
        index = 0
    if index >= len(areas):
        index = len(areas) - 1
    return areas[index]


def format_rollback(applied, depth):
    """Render a completed rollback acknowledgement."""
    return "OK ROLLBACK applied={} depth={}".format(applied, depth)


def require_stat_fields(fields):
    """STATS accepts no key/value arguments."""
    if fields:
        raise CliError("ARG")
