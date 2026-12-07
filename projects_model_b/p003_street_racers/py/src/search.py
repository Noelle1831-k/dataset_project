"""Predicate filters, multi-key ranking, and top-K standings."""

from lexer import parse_int, decode_choice, reject_extra
from domain import CLASSES


def decode_standings(args):
    """Validate optional standings filters and return a normalized plan."""
    allowed = ("class", "sort", "limit", "min")
    if reject_extra(args, allowed):
        return None
    klass = decode_choice(args.get("class"), ("all",) + CLASSES, "all")
    order = decode_choice(args.get("sort"), ("total", "best", "runs", "id"), "total")
    limit = parse_int(args["limit"], 1, 20) if "limit" in args else 5
    minimum = parse_int(args["min"], 0, 10000) if "min" in args else 0
    if klass is None or order is None or limit is None or minimum is None:
        return None
    return {"class": klass, "sort": order, "limit": limit, "min": minimum}


def select_racers(registry, klass, minimum):
    """Filter the garage by class and minimum accumulated score."""
    selected = []
    for racer in registry.racers:
        if klass != "all" and racer.klass != klass:
            continue
        if racer.total < minimum:
            continue
        selected.append(racer)
    return selected


def rank_racers(racers, order):
    """Sort with explicit, deterministic tie-break keys."""
    if order == "best":
        return sorted(racers, key=lambda r: (-r.best, -r.total, -r.runs, r.rid))
    if order == "runs":
        return sorted(racers, key=lambda r: (-r.runs, -r.total, -r.best, r.rid))
    if order == "id":
        return sorted(racers, key=lambda r: (r.rid, -r.total))
    return sorted(racers, key=lambda r: (-r.total, -r.best, -r.runs, r.rid))


def standings(registry, args):
    """Render a top-K leaderboard or an empty-selection error."""
    plan = decode_standings(args)
    if plan is None:
        return ["ERR ARG"]
    pool = select_racers(registry, plan["class"], plan["min"])
    if not pool:
        return ["ERR EMPTY"]
    ranked = rank_racers(pool, plan["sort"])[:plan["limit"]]
    lines = ["OK STANDINGS count=%d" % len(ranked)]
    for pos, racer in enumerate(ranked, 1):
        lines.append("RANK pos=%d id=%s class=%s total=%d best=%d runs=%d"
                     % (pos, racer.rid, racer.klass, racer.total, racer.best, racer.runs))
    return lines
