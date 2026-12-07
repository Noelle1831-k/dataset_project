"""Integer-only statistical rollups and canonical output formatting."""

from lexer import decode_choice, reject_extra
from domain import CLASSES


def percentile_index(count, percent):
    """Nearest-rank index using non-negative integer floor division."""
    if count <= 0:
        return 0
    return ((count - 1) * percent) // 100


def median(values):
    """Exact floor median of a sorted integer sample."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def summarize(registry, klass):
    """Build the integer statistics tuple for all or one racing class."""
    racers = [r for r in registry.racers if klass == "all" or r.klass == klass]
    scores = [item["score"] for item in registry.results
              if klass == "all" or item["klass"] == klass]
    runs = len(scores)
    mean = sum(scores) // runs if runs else 0
    p90 = sorted(scores)[percentile_index(runs, 90)] if runs else 0
    best = max(scores) if scores else 0
    busts = sum(1 for item in registry.results
                if (klass == "all" or item["klass"] == klass) and item["busted"])
    return {
        "racers": len(racers), "runs": runs, "mean": mean,
        "median": median(scores), "p90": p90, "best": best, "busts": busts,
    }


def stats(registry, args):
    """Validate stats filters and emit one compact canonical line."""
    if reject_extra(args, ("class",)):
        return ["ERR ARG"]
    klass = decode_choice(args.get("class"), ("all",) + CLASSES, "all")
    if klass is None:
        return ["ERR ARG"]
    report = summarize(registry, klass)
    return ["OK STATS racers=%d runs=%d mean=%d median=%d p90=%d best=%d busts=%d"
            % (report["racers"], report["runs"], report["mean"], report["median"],
               report["p90"], report["best"], report["busts"])]
