"""Integer statistical rollups and canonical report formatting."""

from lexer import ParseError, decode_name, require_keys
from domain import SEV_MAX, SEV_MIN


def percentile90(values):
    """Nearest-rank 90th percentile over a sorted duration list."""
    if not values:
        raise ValueError("empty")
    index = (90 * len(values) + 99) // 100 - 1
    if index < 0:
        index = 0
    return values[index]


def median_value(values):
    """Middle value for odd counts, floor of the pair mean for even counts."""
    ordered = sorted(values)
    count = len(ordered)
    if count % 2 == 1:
        return ordered[count // 2]
    return (ordered[count // 2 - 1] + ordered[count // 2]) // 2


def compute_rollup(entries):
    """Aggregate count, severity and duration statistics."""
    if not entries:
        return None
    total_sev = 0
    max_sev = 0
    total_dur = 0
    durations = []
    for entry in entries:
        total_sev += entry.severity
        total_dur += entry.duration
        durations.append(entry.duration)
        if entry.severity > max_sev:
            max_sev = entry.severity
    count = len(entries)
    return {
        "count": count,
        "avg_sev_bp": total_sev * 1000 // count,
        "max_sev": max_sev,
        "total_dur": total_dur,
        "med_dur": median_value(durations),
        "p90_dur": percentile90(sorted(durations)),
    }


def parse_report(fields):
    """REPORT takes exactly one of patient= or symptom=."""
    require_keys(fields, (), ("patient", "symptom"))
    has_patient = "patient" in fields
    has_symptom = "symptom" in fields
    if has_patient == has_symptom:
        raise ParseError("SYNTAX")
    if has_patient:
        return "patient", decode_name(fields["patient"])
    return "symptom", decode_name(fields["symptom"])


def render_report(key, value, stats):
    """Single-line report with all integer metrics."""
    if stats is None:
        return "ERR EMPTY"
    return (
        "REPORT %s=%s count=%d avg_sev_bp=%d max_sev=%d "
        "total_dur=%d med_dur=%d p90_dur=%d"
    ) % (
        key, value, stats["count"], stats["avg_sev_bp"], stats["max_sev"],
        stats["total_dur"], stats["med_dur"], stats["p90_dur"],
    )


def severity_band(avg_bp):
    """Classify an average severity into a deterministic band label."""
    if avg_bp >= 8000:
        return "critical"
    if avg_bp >= 6000:
        return "elevated"
    if avg_bp >= 4000:
        return "moderate"
    return "low"


def clamp_severity(value):
    """Clamp helper kept for defensive aggregate paths."""
    if value < SEV_MIN:
        return SEV_MIN
    if value > SEV_MAX:
        return SEV_MAX
    return value
