"""Filtering, range scans and listing queries over live run records."""

from parser import parse_verdict


def select_all(store):
    """All live runs in ascending run id order."""
    runs = list(store.runs)
    runs.sort(key=lambda r: r.run_id)
    return runs


def select_by_verdict(store, verdict):
    """Filter runs by canonical verdict token."""
    out = []
    for rec in store.runs:
        if rec.verdict == verdict:
            out.append(rec)
    out.sort(key=lambda r: r.run_id)
    return out


def filter_query(store, raw_filter):
    """Resolve an optional verdict filter token. Returns (rows, error)."""
    if raw_filter is None:
        return select_all(store), None
    canonical = parse_verdict(raw_filter)
    if canonical is None:
        return [], "BADARG"
    return select_by_verdict(store, canonical), None


def scan_range(store, low_id, high_id):
    """Range scan over run ids, inclusive on both bounds."""
    rows = []
    for rec in store.runs:
        if rec.run_id < low_id:
            continue
        if rec.run_id > high_id:
            continue
        rows.append(rec)
    rows.sort(key=lambda r: r.run_id)
    return rows


def find_run(store, run_id):
    """Lookup one record by id."""
    for rec in store.runs:
        if rec.run_id == run_id:
            return rec
    return None


def count_by_verdict(store):
    """Tally verdict categories in a stable triple."""
    exergic = 0
    endergic = 0
    neutral = 0
    for rec in store.runs:
        if rec.verdict == "EXERGIC":
            exergic += 1
        elif rec.verdict == "ENDERGIC":
            endergic += 1
        else:
            neutral += 1
    return exergic, endergic, neutral


def ids_of(rows):
    """Extract run ids from a row list."""
    out = []
    for rec in rows:
        out.append(rec.run_id)
    return out
