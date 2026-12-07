"""Predicate filters, multi-key ordering and top-K selection."""


def filter_links(links, color=None, min_size=None):
    """Keep chain records satisfying the optional colour/size predicates."""
    selected = []
    for link in links:
        if color is not None and link.color != color:
            continue
        if min_size is not None and link.size < min_size:
            continue
        selected.append(link)
    return selected


def sort_key(mode):
    """Return a deterministic tuple key with id as the final tie-break."""
    if mode == "score":
        return lambda link: (-link.score, -link.size, link.seq)
    if mode == "size":
        return lambda link: (-link.size, -link.score, link.seq)
    if mode == "color":
        return lambda link: (link.color, -link.score, link.seq)
    return lambda link: (link.seq,)


def select_links(links, mode="score", limit=10):
    """Sort filtered links and retain the first K entries."""
    ordered = sorted(links, key=sort_key(mode))
    return ordered[:limit]


def is_valid_sort(mode):
    return mode in ("id", "score", "size", "color")
