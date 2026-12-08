"""Statistical rollups and fixed protocol output formatting."""

from domain import coverage_bps


def median(sorted_values):
    """Return the integer lower-middle average for even-sized samples."""
    count = len(sorted_values)
    if count == 0:
        return 0
    left = sorted_values[(count - 1) // 2]
    right = sorted_values[count // 2]
    return (left + right) // 2


def percentile(sorted_values, percent):
    """Return the nearest-rank sample at the requested percentile."""
    if not sorted_values:
        return 0
    index = (len(sorted_values) * percent + 99) // 100 - 1
    return sorted_values[max(0, min(index, len(sorted_values) - 1))]


def summarize(units):
    """Compute the report model without any floating-point arithmetic."""
    if not units:
        return None
    values = sorted(unit.bps for unit in units)
    total = sum(unit.total for unit in units)
    covered = sum(unit.covered for unit in units)
    best = min(units, key=lambda unit: (-unit.bps, unit.uid))
    worst = min(units, key=lambda unit: (unit.bps, unit.uid))
    return {
        "count": len(units),
        "gaps": sum(1 for unit in units if unit.status == "GAP"),
        "total": total,
        "covered": covered,
        "overall": coverage_bps(total, covered),
        "mean": sum(values) // len(values),
        "median": median(values),
        "p90": percentile(values, 90),
        "best": best,
        "worst": worst,
    }


def build_report(units):
    """Render the multi-line aggregate report contract."""
    data = summarize(units)
    if data is None:
        return ["REPORT count=0 gaps=0", "EMPTY"]
    return [
        f"REPORT count={data['count']} gaps={data['gaps']}",
        f"TOTAL lines={data['total']} covered={data['covered']} bps={data['overall']}",
        f"MEAN bps={data['mean']} MEDIAN bps={data['median']} P90 bps={data['p90']}",
        f"BEST id={data['best'].uid} bps={data['best'].bps}",
        f"WORST id={data['worst'].uid} bps={data['worst'].bps}",
    ]
