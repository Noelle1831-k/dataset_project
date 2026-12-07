"""Filtered listing, top-K ranking and aggregate query dispatch."""

from parser import parse_uint, parse_format
from store import get_asset
import ranking
import analytics


def accepted(asset, wanted):
    if wanted is None:
        return True
    return asset["exports"] > 0 and asset["last_format"] == wanted


def collect(state, wanted):
    picked = []
    for asset in state["assets"]:
        if accepted(asset, wanted):
            picked.append(asset)
    return picked


def format_label(asset):
    if asset["exports"] == 0:
        return "none"
    return asset["last_format"]


def query_rank(state, tokens):
    count = parse_uint(tokens[2], 1, 12)
    if count is None:
        return "ERR RANGE"
    wanted = None
    if len(tokens) == 4:
        wanted = parse_format(tokens[3])
        if wanted is None:
            return "ERR FORMAT"
    rows = ranking.top_assets(state, count, wanted)
    lines = []
    position = 1
    for asset in rows:
        score = analytics.asset_score(asset)
        lines.append("RANK {} {} {} {} {}".format(
            position, asset["id"], score, asset["width"] * asset["height"],
            format_label(asset)))
        position += 1
    lines.append("END {}".format(len(rows)))
    return "\n".join(lines)


def query_list(state, tokens):
    wanted = None
    if len(tokens) == 3:
        wanted = parse_format(tokens[2])
        if wanted is None:
            return "ERR FORMAT"
    rows = ranking.order_assets(collect(state, wanted))
    lines = ["LIST {}".format(len(rows))]
    for asset in rows:
        lines.append("ITEM {} {} {} {} {}".format(
            asset["id"], asset["width"], asset["height"],
            len(asset["layers"]), format_label(asset)))
    lines.append("END {}".format(len(rows)))
    return "\n".join(lines)


def run_query(state, tokens):
    if len(tokens) < 2:
        return "ERR SYNTAX"
    if tokens[1] == "stats" and len(tokens) == 2:
        return analytics.stats_report(state)
    if tokens[1] == "rank":
        if len(tokens) < 3 or len(tokens) > 4:
            return "ERR SYNTAX"
        return query_rank(state, tokens)
    if tokens[1] == "list":
        if len(tokens) > 3:
            return "ERR SYNTAX"
        return query_list(state, tokens)
    return "ERR SYNTAX"
