"""Integer estimate formulas, grade classification, and aggregate reporting."""

import parser
import store as store_mod


def grade_for(elapsed):
    """Classify elapsed milliseconds with strict upper thresholds."""
    if elapsed < 10000:
        return "FAST"
    if elapsed < 60000:
        return "NORMAL"
    if elapsed < 300000:
        return "SLOW"
    return "EXTREME"


def metrics(item):
    """Compute all exact integer build components for one project."""
    compile_ms = item.loc * item.complexity // 50 + item.modules * 180 + 400
    link_ms = item.modules * 220 + (item.loc // 100) * 30 + 150
    test_ms = (item.loc * item.complexity) // 120 + item.modules * 70 + 200
    raw = compile_ms + link_ms + test_ms
    elapsed = (raw + item.team - 1) // item.team
    return {
        "compile": compile_ms,
        "link": link_ms,
        "test": test_ms,
        "raw": raw,
        "elapsed": elapsed,
        "grade": grade_for(elapsed),
    }


def cmd_est(store, args):
    """Validate EST and render its seven numeric/classification fields."""
    if len(args) != 1 or not parser.valid_id(args[0]):
        return "ERR ARG"
    item = store_mod.find_item(store, args[0])
    if item is None:
        return "ERR NOT_FOUND"
    m = metrics(item)
    return "OK EST {} {} {} {} {} {} {}".format(
        item.id,
        m["compile"],
        m["link"],
        m["test"],
        m["raw"],
        m["elapsed"],
        m["grade"],
    )


def median_of(values):
    """Exact lower-middle median for even sizes, preserving integer parity."""
    ordered = sorted(values)
    n = len(ordered)
    if n == 0:
        return 0
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    pair_sum = ordered[mid - 1] + ordered[mid]
    return pair_sum // 2


def cmd_stats(store, args):
    """Aggregate count, sum, mean, median, extrema, and grade buckets."""
    if len(args) != 0:
        return "ERR ARG"
    values = []
    buckets = {"FAST": 0, "NORMAL": 0, "SLOW": 0, "EXTREME": 0}
    for item in store_mod.items(store):
        m = metrics(item)
        elapsed = m["elapsed"]
        values.append(elapsed)
        buckets[m["grade"]] += 1
    n = len(values)
    if n == 0:
        return "OK STATS 0 0 0 0 0 0 0 0 0 0"
    total = sum(values)
    mean = total // n
    median = median_of(values)
    low = min(values)
    high = max(values)
    return "OK STATS {} {} {} {} {} {} {} {} {} {}".format(
        n,
        total,
        mean,
        median,
        low,
        high,
        buckets["FAST"],
        buckets["NORMAL"],
        buckets["SLOW"],
        buckets["EXTREME"],
    )
