"""Deterministic multi-key ranking and bounded top-k projection."""

import parser
import store


def ranks_before(left, right):
    if left["score"] != right["score"]:
        return left["score"] > right["score"]
    if left["chars"] != right["chars"]:
        return left["chars"] < right["chars"]
    return left["id"] < right["id"]


def sort_items(items):
    arr = list(items)
    for i in range(1, len(arr)):
        cur = arr[i]
        j = i - 1
        while j >= 0 and ranks_before(cur, arr[j]):
            arr[j + 1] = arr[j]
            j -= 1
        arr[j + 1] = cur
    return arr


def op_top(st, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    k = parser.parse_int(args[0])
    tag = args[1]
    if not parser.in_range(k, 0, 100):
        return ["ERR ARG"]
    if tag != "*" and not parser.valid_tag(tag):
        return ["ERR ARG"]
    pool = store.list_items(st, tag)
    ordered = sort_items(pool)
    take = k
    if take > len(ordered):
        take = len(ordered)
    lines = ["TOPK " + str(take)]
    for i in range(take):
        item = ordered[i]
        lines.append("R{0} {1} {2} {3}".format(i + 1, item["id"], item["score"], item["chars"]))
    return lines
