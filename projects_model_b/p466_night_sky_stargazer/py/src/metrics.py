"""Statistical rollups and canonical output formatting."""
from domain import KINDS


def format_object(obj):
    """Serialize one catalog record as a stable protocol line."""
    return (f"OBJ {obj.id} {obj.kind} {obj.magnitude} {obj.ra} "
            f"{obj.dec} {obj.constellation}")


def calculate(registry):
    """Compute the report aggregates without floating point."""
    rows = registry.items()
    total = 0
    for obj in rows:
        total += obj.magnitude
    magnitudes = sorted(obj.magnitude for obj in rows)
    count = len(magnitudes)
    mean = total // count if count else 0
    if not count:
        median = 0
    elif count % 2:
        median = magnitudes[count // 2]
    else:
        median = (magnitudes[count // 2 - 1] + magnitudes[count // 2]) // 2
    north = sum(1 for obj in rows if obj.dec > 0)
    kinds = registry.kind_counts()
    return count, kinds, mean, median, north


def report_line(registry):
    """Render the single-line catalog report."""
    count, kinds, mean, median, north = calculate(registry)
    labels = " ".join(f"{kind.lower()}={kinds[kind]}" for kind in KINDS)
    return (f"REPORT count={count} {labels} mean_mag={mean} "
            f"median_mag={median} north={north}")
