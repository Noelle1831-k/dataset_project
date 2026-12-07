"""Predicate filtering, reverse graph scans and multi-key ordering."""

from domain import MAX_COMPLEXITY, MIN_COMPLEXITY, node_line, parse_kind
from lexer import fail, parse_ident, parse_int, parse_options
from metrics import summary_line

IMPACT_USAGE = "IMPACT id [depth=...]"
FILTER_USAGE = "FILTER [kind=...] [min=...] [max=...] [sort=...] [limit=...]"
SORT_FIELDS = ("id", "complexity", "deps", "fanout")


def impact(registry, tokens):
    """Report reverse transitive dependents up to a bounded depth."""
    if len(tokens) not in (1, 2):
        fail("ARGS", IMPACT_USAGE)
    ident = parse_ident(tokens[0])
    registry.get(ident)
    depth = 3
    if len(tokens) == 2:
        opts = parse_options([tokens[1]], {"depth"})
        depth = parse_int(opts["depth"], 0, 10, "depth")
    visited = {ident}
    frontier = registry.direct_dependents(ident)
    distance = 1
    hits = []
    for dep in frontier:
        visited.add(dep)
        hits.append((distance, dep))
    while frontier and distance < depth:
        following = []
        for current in frontier:
            for dep in registry.direct_dependents(current):
                if dep not in visited:
                    visited.add(dep)
                    hits.append((distance + 1, dep))
                    following.append(dep)
        frontier = following
        distance += 1
    hits.sort(key=lambda item: (item[0], item[1]))
    selected = [item for item in hits if item[0] <= depth]
    lines = ["OK IMPACT id={} depth={} count={}".format(ident, depth, len(selected))]
    for dist, dep in selected:
        node = registry.get(dep)
        lines.append("HIT {} id={} complexity={}".format(dist, node.ident, node.complexity))
    return lines


def _sort_key(node, field, registry):
    if field == "complexity":
        return (-node.complexity, node.ident)
    if field == "deps":
        return (-node.dep_count, node.ident)
    if field == "fanout":
        return (-len(registry.direct_dependents(node.ident)), node.ident)
    return (node.ident,)


def filter_nodes(registry, tokens):
    """Apply inclusive predicates, deterministic sorting and a top-K cap."""
    opts = parse_options(tokens, {"kind", "min", "max", "sort", "limit"})
    kind = parse_kind(opts["kind"]) if "kind" in opts else None
    low = parse_int(opts["min"], MIN_COMPLEXITY, MAX_COMPLEXITY, "min") if "min" in opts else MIN_COMPLEXITY
    high = parse_int(opts["max"], MIN_COMPLEXITY, MAX_COMPLEXITY, "max") if "max" in opts else MAX_COMPLEXITY
    if low > high:
        fail("RANGE", "min>max")
    order = opts.get("sort", "id")
    if order not in SORT_FIELDS:
        fail("ARGS", "sort=" + order)
    limit = None
    if "limit" in opts:
        limit = parse_int(opts["limit"], 0, 1000, "limit")
    matched = []
    for node in registry.all_nodes():
        if kind is not None and node.kind != kind:
            continue
        if low <= node.complexity <= high:
            matched.append(node)
    matched.sort(key=lambda node: _sort_key(node, order, registry))
    values = [node.complexity for node in matched]
    shown = matched if limit is None else matched[:limit]
    lines = [summary_line(len(matched), len(shown), values)]
    for node in shown:
        lines.append(node_line(node, len(registry.direct_dependents(node.ident))))
    return lines
