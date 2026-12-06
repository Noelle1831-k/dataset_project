"""Listing, filtering, and range-style snapshot queries."""

from parser import ERR_DOMAIN, valid_cat


def ordered_entries(pool):
    """Deterministic listing order: cents desc, category, id."""
    return sorted(pool, key=lambda entry: entry.sortkey())


def list_rows(state, cat=None):
    """Return (entries, total) for the whole store or one category."""
    if cat is None:
        pool = list(state.entries.values())
    else:
        pool = []
        for entry in state.entries.values():
            if entry.cat == cat:
                pool.append(entry)
    pool = ordered_entries(pool)
    total = 0
    for entry in pool:
        total += entry.cents
    return pool, total


def do_list(state, toks):
    """Render the LIST protocol block."""
    if len(toks) == 2:
        if not valid_cat(toks[1]):
            return ERR_DOMAIN
        pool, total = list_rows(state, toks[1])
    else:
        pool, total = list_rows(state)
    out = ["LIST %d %d" % (len(pool), total)]
    for entry in pool:
        out.append("%s %s %s %d" % (entry.id, entry.kind, entry.cat, entry.cents))
    return "\n".join(out)


def scan_range(state, lo, hi):
    """Count expenses whose cents fall inside the closed interval."""
    hits = []
    for entry in state.expenses():
        if entry.cents >= lo and entry.cents <= hi:
            hits.append(entry)
    return hits
