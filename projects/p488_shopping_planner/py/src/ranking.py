"""Deterministic top-K ranking by line cost with priority and id tie-breaks."""

import parser
import query
import store


def line_cost(item):
    return item["qty"] * item["price"]


def rank_key(item):
    return (-line_cost(item), -item["priority"], item["id"])


def ranked_unchecked(list_id):
    picks = query.unchecked_of(list_id)
    picks.sort(key=rank_key)
    return picks


def handle_top(tokens):
    if len(tokens) != 3:
        print("ERR ARG")
        return
    list_id = parser.require_int(tokens[1], 1, 1000000)
    if list_id is None:
        return
    limit = parser.require_int(tokens[2], 1, 1000)
    if limit is None:
        return
    if store.find_list(list_id) is None:
        print("ERR NO_LIST")
        return
    picks = ranked_unchecked(list_id)
    if len(picks) > limit:
        picks = picks[:limit]
    parts = ["TOP", str(len(picks))]
    for entry in picks:
        parts.append("%d:%d" % (entry["id"], line_cost(entry)))
    print(" ".join(parts))
