"""Predicate filtering, deterministic sorting, and node result rendering."""

from lexer import CliError, read_enum, read_int, require_args
from domain import COLORS


def _filter_matches(node, color, low, high):
    """Evaluate the inclusive filter predicate for one node."""
    if color is not None and node.color != color:
        return False
    if node.weight < low or node.weight > high:
        return False
    return True


def filter_nodes(registry, args):
    """Handle FILTER and return the summary plus canonical node lines."""
    require_args(args, {"color", "min_weight", "max_weight", "sort", "order", "limit"})
    color = read_enum(args, "color", COLORS, None) if "color" in args else None
    low = read_int(args, "min_weight", 0, 0, 100)
    high = read_int(args, "max_weight", 100, 0, 100)
    sort_key = read_enum(args, "sort", ("id", "weight"), "id")
    order = read_enum(args, "order", ("asc", "desc"), "asc")
    limit = read_int(args, "limit", 20, 1, 100)
    if low > high:
        raise CliError("BAD_ARG")
    matches = [node for node in registry.nodes.values()
               if _filter_matches(node, color, low, high)]
    if sort_key == "weight":
        matches.sort(key=lambda node: (node.weight, node.ident), reverse=(order == "desc"))
        if order == "desc":
            matches.sort(key=lambda node: node.ident)
            matches.sort(key=lambda node: node.weight, reverse=True)
    else:
        matches.sort(key=lambda node: node.ident, reverse=(order == "desc"))
    total = len(matches)
    shown = matches[:limit]
    lines = ["OK FILTER total=%d shown=%d" % (total, len(shown))]
    for node in shown:
        lines.append("NODE id=%s label=%s color=%s weight=%d" %
                     (node.ident, node.label, node.color, node.weight))
    return lines
