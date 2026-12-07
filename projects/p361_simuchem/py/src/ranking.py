"""Deterministic multi-key ranking with ascending run id tie-breaking."""

KEY_FIELDS = {
    "RATE": "rate",
    "YIELD": "yield_pct",
    "ACTIVATION": "activation",
    "DELTA": "delta_e",
}


def key_value(rec, key):
    """Project a record onto its ranking key."""
    field = KEY_FIELDS.get(key)
    if field is None:
        return 0
    return getattr(rec, field)


def sort_desc(rows, key):
    """Descending primary key, ascending run id as the tie-break."""
    decorated = []
    for rec in rows:
        decorated.append((key_value(rec, key), rec))
    decorated.sort(key=lambda pair: (-pair[0], pair[1].run_id))
    return decorated


def top_k(store, k, key):
    """Top-k entries as (position, runId, value) triples."""
    base = sort_desc(store.runs, key)
    limit = k
    if limit > len(base):
        limit = len(base)
    out = []
    pos = 1
    idx = 0
    while idx < limit:
        val, rec = base[idx]
        out.append((pos, rec.run_id, val))
        pos += 1
        idx += 1
    return out


def rank_positions(rows, key):
    """Stable ordinal positions for an already sorted row list."""
    out = []
    pos = 1
    for rec in rows:
        out.append((pos, rec.run_id, key_value(rec, key)))
        pos += 1
    return out


def best_run(store, key):
    """Return the winning record or None when there is nothing to rank."""
    if len(store.runs) == 0:
        return None
    ranked = sort_desc(store.runs, key)
    return ranked[0][1]
