"""Range scans over the registry and deterministic listing output."""


def list_key(scale):
    """Sort key: smaller scales first, then name, then identifier."""
    return (scale.degree_count(), scale.name, scale.id)


def collect_range(store, low, high):
    """Return scales whose degree count falls inside [low, high]."""
    picked = []
    for scale in store.all_scales():
        count = scale.degree_count()
        if count < low:
            continue
        if count > high:
            continue
        picked.append(scale)
    return picked


def list_scales(store, low, high):
    """Format the listing block and report how many rows were emitted."""
    picked = collect_range(store, low, high)
    picked.sort(key=list_key)
    lines = []
    for scale in picked:
        lines.append(
            "SCALE "
            + scale.id
            + " "
            + scale.name
            + " "
            + str(scale.root)
            + " "
            + str(scale.degree_count())
            + " "
            + str(scale.span())
            + " "
            + str(scale.plays)
        )
    lines.append("END " + str(len(picked)))
    return len(picked), lines


def find_by_name(store, name):
    """Linear scan helper used by statistics and diagnostics."""
    hits = []
    for scale in store.all_scales():
        if scale.name == name:
            hits.append(scale)
    return hits
