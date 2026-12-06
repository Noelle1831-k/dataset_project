"""Aggregate statistics and optimization recommendations."""

import ranking
import store


def recommendation(state, item):
    depth = store.depth_of(state, item["id"])
    if depth >= 4:
        return "DEEP"
    if item["cc"] >= 15:
        return "BRANCH"
    if item["dup"] >= 3000:
        return "DUPLICATE"
    return "SCORE"


def stats(state, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    items = list(state["items"].values())
    count = len(items)
    total_loc = sum(item["loc"] for item in items)
    total_cc = sum(item["cc"] for item in items)
    total_score = sum(ranking.score(state, item) for item in items)
    total_dup = sum(item["dup"] for item in items)
    max_depth = max((store.depth_of(state, item["id"]) for item in items), default=0)
    high = sum(1 for item in items if ranking.risk(state, item) == "HIGH")
    avg_score = total_score // count if count else 0
    avg_dup = total_dup // count if count else 0
    lines = ["STATS %d %d %d %d %d %d %d" % (
        count, total_loc, total_cc, avg_score, max_depth, high, avg_dup)]
    unsafe = [item for item in items if ranking.risk(state, item) == "HIGH"]
    unsafe.sort(key=lambda item: (-ranking.score(state, item), item["id"]))
    for item in unsafe[:3]:
        lines.append("REC %d %s" % (item["id"], recommendation(state, item)))
    lines.append("END")
    return lines
