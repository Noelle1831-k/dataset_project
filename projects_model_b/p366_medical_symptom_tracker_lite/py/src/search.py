"""Predicate filtering, bounded range scans and leaderboard ranking."""

from lexer import ParseError, decode_int, decode_name, require_keys
from domain import DEFAULT_RANK, MAX_RANK, SEV_MAX, SEV_MIN


def parse_filter(fields):
    """Decode FILTER criteria, validating the severity window."""
    require_keys(fields, (), ("patient", "symptom", "min_sev", "max_sev"))
    criteria = {"patient": None, "symptom": None, "min_sev": SEV_MIN, "max_sev": SEV_MAX}
    if "patient" in fields:
        criteria["patient"] = decode_name(fields["patient"])
    if "symptom" in fields:
        criteria["symptom"] = decode_name(fields["symptom"])
    if "min_sev" in fields:
        criteria["min_sev"] = decode_int(fields["min_sev"], SEV_MIN, SEV_MAX)
    if "max_sev" in fields:
        criteria["max_sev"] = decode_int(fields["max_sev"], SEV_MIN, SEV_MAX)
    if criteria["min_sev"] > criteria["max_sev"]:
        raise ParseError("BAD_ARG")
    return criteria


def match_entry(entry, criteria):
    """Predicate shared by FILTER and aggregate scans."""
    if criteria["patient"] is not None and entry.patient != criteria["patient"]:
        return False
    if criteria["symptom"] is not None and entry.symptom != criteria["symptom"]:
        return False
    if entry.severity < criteria["min_sev"]:
        return False
    if entry.severity > criteria["max_sev"]:
        return False
    return True


def filter_entries(registry, criteria):
    """Collect matching entries sorted by severity, duration, then id."""
    matched = []
    for entry in registry.all_entries():
        if match_entry(entry, criteria):
            matched.append(entry)
    matched.sort(key=lambda item: (-item.severity, -item.duration, item.sid))
    return matched


def render_filter(entries):
    """Two-part FILTER response: header count plus ITEM rows."""
    lines = ["FILTER %d" % len(entries)]
    for entry in entries:
        lines.append(entry.render())
    return lines


def parse_leaderboard(fields):
    """Decode optional symptom and k bounds for ranking."""
    require_keys(fields, (), ("symptom", "k"))
    symptom = None
    if "symptom" in fields:
        symptom = decode_name(fields["symptom"])
    rank = DEFAULT_RANK
    if "k" in fields:
        rank = decode_int(fields["k"], 1, MAX_RANK)
    return symptom, rank


def leaderboard(registry, symptom, rank):
    """Aggregate per-patient severity and order by average, volume, name."""
    totals = {}
    for entry in registry.all_entries():
        if symptom is not None and entry.symptom != symptom:
            continue
        slot = totals.get(entry.patient)
        if slot is None:
            totals[entry.patient] = [entry.severity, 1]
        else:
            slot[0] += entry.severity
            slot[1] += 1
    rows = []
    for patient, slot in totals.items():
        avg_bp = slot[0] * 1000 // slot[1]
        rows.append((patient, avg_bp, slot[1]))
    rows.sort(key=lambda row: (-row[1], -row[2], row[0]))
    return rows[:rank]


def render_leaderboard(rows):
    """Header count followed by fixed-width RANK rows."""
    lines = ["LEADERBOARD %d" % len(rows)]
    for index, row in enumerate(rows, start=1):
        lines.append("RANK %d %s %d %d" % (index, row[0], row[1], row[2]))
    return lines
