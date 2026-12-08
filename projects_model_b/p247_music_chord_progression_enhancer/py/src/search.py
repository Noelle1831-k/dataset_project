"""Predicate filtering, multi-key sorting, and limited result rendering."""


def matches(chord, filters):
    """Test a chord against root, quality, and beat range predicates."""
    if "root" in filters and chord.root != filters["root"]:
        return False
    if "quality" in filters and chord.quality != filters["quality"]:
        return False
    if "min_beats" in filters and chord.beats < filters["min_beats"]:
        return False
    if "max_beats" in filters and chord.beats > filters["max_beats"]:
        return False
    return True


def select(registry, filters):
    """Scan insertion order before applying ordering and limit."""
    return [registry.items[cid] for cid in registry.order if matches(registry.items[cid], filters)]


def render(registry, filters):
    """Render a deterministic MATCH header and canonical chord rows."""
    chosen = select(registry, filters)
    mode = filters.get("sort", "id")
    if mode == "score":
        chosen.sort(key=lambda chord: (-chord.score(registry.previous_root(chord.cid)), chord.cid))
    else:
        chosen.sort(key=lambda chord: chord.cid)
    limit = filters.get("limit")
    if limit is not None:
        chosen = chosen[:limit]
    lines = ["MATCH {}".format(len(chosen))]
    for chord in chosen:
        lines.append(chord.row(registry.previous_root(chord.cid)))
    return lines
