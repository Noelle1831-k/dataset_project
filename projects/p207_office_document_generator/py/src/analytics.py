"""Aggregate integer statistics and report line formatting."""

import query
import store


def total_units(state):
    total = 0
    for _doc, block in query.all_blocks(state):
        total += store.block_cost(block["kind"], block["units"])
    return total


def block_count(state):
    count = 0
    for doc in query.docs_in_order(state):
        count += len(doc["blocks"])
    return count


def median_cost(costs):
    if not costs:
        return 0
    ordered = list(costs)
    ordered.sort()
    return ordered[(len(ordered) - 1) // 2]


def outlier_count(costs, mean):
    if not costs:
        return 0
    limit = mean * 2
    count = 0
    for cost in costs:
        if cost > limit:
            count += 1
    return count


def summarize(state):
    docs = len(state["order"])
    blocks = block_count(state)
    units = total_units(state)
    costs = query.block_costs(state)
    mean = 0
    if docs > 0:
        mean = units // docs
    block_mean = 0
    if blocks > 0:
        block_mean = units // blocks
    return {"docs": docs, "blocks": blocks, "units": units, "mean": mean,
            "median": median_cost(costs), "outliers": outlier_count(costs, block_mean)}


def format_stats(stats):
    return ("STATS docs=%d blocks=%d units=%d mean=%d median=%d outliers=%d"
            % (stats["docs"], stats["blocks"], stats["units"], stats["mean"],
               stats["median"], stats["outliers"]))


def type_breakdown(state):
    """Count documents per declared type, in declaration order."""
    result = []
    for doc_type in ("LETTER", "MEMO", "REPORT", "SLIDES"):
        count = 0
        for doc in query.docs_of_type(state, doc_type):
            count += 1
        result.append((doc_type, count))
    return result


def largest_doc(state):
    best = None
    for doc in query.docs_in_order(state):
        cost = store.doc_cost(doc)
        if best is None or cost > best[1]:
            best = (doc["id"], cost)
    return best
