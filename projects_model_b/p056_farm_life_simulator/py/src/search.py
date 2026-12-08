"""Predicate filtering, multi-key ordering and limited row projection."""

import domain
from lexer import LexError, optional_int

SORT_KEYS = ("id", "name", "value")
KINDS = ("crop", "animal")


def collect(registry, kind):
    """Gather active occupants as flat row dicts."""
    rows = []
    if kind == "crop":
        for plot in registry.plots:
            if plot["crop"]:
                rows.append({"id": plot["id"], "name": plot["crop"],
                             "value": plot["progress"]})
    else:
        for pen in registry.pens:
            if pen["animal"]:
                rows.append({"id": pen["id"], "name": pen["animal"],
                             "value": pen["produced"]})
    return rows


def apply_filters(rows, minimum):
    """Keep only rows whose scalar value reaches the requested floor."""
    kept = []
    for row in rows:
        if row["value"] >= minimum:
            kept.append(row)
    return kept


def sort_rows(rows, key):
    """Deterministic ordering with the row id as the final tie-breaker."""
    if key == "name":
        return sorted(rows, key=lambda row: (row["name"], row["id"]))
    if key == "value":
        return sorted(rows, key=lambda row: (-row["value"], row["id"]))
    return sorted(rows, key=lambda row: row["id"])


def render_rows(rows, kind):
    """Project the surviving rows into canonical ROW/END output lines."""
    lines = []
    total = 0
    for row in rows:
        total += row["value"]
        lines.append("ROW id=%d kind=%s name=%s value=%d"
                     % (row["id"], kind, row["name"], row["value"]))
    lines.append("END count=%d total=%d" % (len(rows), total))
    return lines


def run_filter(registry, pairs):
    """Execute a FILTER command end to end."""
    raw_kind = pairs.get("kind")
    if raw_kind is None:
        raise LexError("ERR MISSING_ARG")
    kind = raw_kind.lower()
    if kind not in KINDS:
        raise LexError("ERR BAD_KIND")
    raw_sort = pairs.get("sort")
    sort_key = "id" if raw_sort is None else raw_sort.lower()
    if sort_key not in SORT_KEYS:
        raise LexError("ERR BAD_SORT")
    minimum = optional_int(pairs, "min", 0, 0, 100000)
    limit = optional_int(pairs, "limit", 0, 0, 50)
    rows = collect(registry, kind)
    rows = apply_filters(rows, minimum)
    rows = sort_rows(rows, sort_key)
    if limit > 0 and len(rows) > limit:
        rows = rows[:limit]
    return render_rows(rows, kind)
