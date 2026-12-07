"""Predicate filtering, stable sorting and leaderboard selection."""

import domain
import lexer


def filter_expressions(registry, args):
    allowed = {"kind", "region", "status", "min_score", "max_score"}
    if any(key not in allowed for key in args):
        return ["ERR ARG"]
    kind = args.get("kind")
    if kind is not None and kind not in domain.KINDS:
        return ["ERR ARG"]
    region, err = lexer.read_text(args, "region", 16, False, None)
    if err:
        return ["ERR " + err]
    status, err = lexer.read_text(args, "status", 8, False, None)
    if err:
        return ["ERR " + err]
    if status is not None and status not in domain.STATUSES:
        return ["ERR ARG"]
    low, err = lexer.to_int(args.get("min_score"), 0, 10000, 0)
    if err:
        return ["ERR " + err]
    high, err = lexer.to_int(args.get("max_score"), 0, 10000, 10000)
    if err:
        return ["ERR " + err]
    if low > high:
        return ["ERR RANGE"]
    chosen = []
    for expr in registry.ordered():
        if kind is not None and expr.kind != kind:
            continue
        if region is not None and expr.region != region:
            continue
        if status is not None and expr.status != status:
            continue
        if expr.score < low or expr.score > high:
            continue
        chosen.append(expr)
    chosen.sort(key=lambda item: (-item.score, item.ident))
    lines = ["FILTER COUNT=%d" % len(chosen)]
    lines.extend("EXPR " + expr.record() for expr in chosen)
    return lines


def leaderboard(registry, args):
    allowed = {"k", "kind", "region"}
    if any(key not in allowed for key in args):
        return ["ERR ARG"]
    k, err = lexer.to_int(args.get("k"), 1, 100, 5)
    if err:
        return ["ERR " + err]
    kind = args.get("kind")
    if kind is not None and kind not in domain.KINDS:
        return ["ERR ARG"]
    region, err = lexer.read_text(args, "region", 16, False, None)
    if err:
        return ["ERR " + err]
    chosen = [expr for expr in registry.ordered()
              if expr.status == "active"
              and (kind is None or expr.kind == kind)
              and (region is None or expr.region == region)]
    chosen.sort(key=lambda item: (-item.score, item.ident))
    chosen = chosen[:k]
    lines = ["LEADERBOARD COUNT=%d" % len(chosen)]
    for index, expr in enumerate(chosen, 1):
        lines.append("RANK %d id=%s score=%d kind=%s region=%s" %
                     (index, expr.ident, expr.score, expr.kind, expr.region))
    return lines
