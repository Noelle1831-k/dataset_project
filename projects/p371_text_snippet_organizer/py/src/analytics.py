"""Aggregate statistics and greedy word-wrap rendering."""

import parser
import query
import store


def tag_arg(value):
    if value == "*":
        return "*"
    if not parser.valid_tag(value):
        return None
    return value


def op_stats(st, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    tag = tag_arg(args[0])
    if tag is None:
        return ["ERR ARG"]
    items = query.collect_tag(st, tag)
    if len(items) == 0:
        return ["STATS 0 0 0 0 0 0"]
    total = 0
    low = None
    high = None
    vals = []
    for item in items:
        total += item["chars"]
        vals.append(item["chars"])
        if low is None or item["score"] < low:
            low = item["score"]
        if high is None or item["score"] > high:
            high = item["score"]
    vals.sort()
    n = len(vals)
    if n % 2 == 1:
        median = vals[n // 2]
    else:
        median = (vals[n // 2 - 1] + vals[n // 2]) // 2
    return ["STATS {0} {1} {2} {3} {4} {5}".format(n, total, total // n, median, low, high)]


def wrap_words(desc, width):
    words = desc.split()
    rows = []
    cur = ""
    for word in words:
        if len(cur) == 0:
            cur = word
        elif len(cur) + 1 + len(word) <= width:
            cur = cur + " " + word
        else:
            rows.append(cur)
            cur = word
    if len(cur) > 0:
        rows.append(cur)
    return rows


def op_wrap(st, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    sid = args[0]
    width = parser.parse_int(args[1])
    if not parser.valid_id(sid) or not parser.in_range(width, 1, 200):
        return ["ERR ARG"]
    item = store.get_item(st, sid)
    if item is None:
        return ["ERR NOTFOUND"]
    rows = wrap_words(item["desc"], width)
    lines = ["WRAP " + str(len(rows))]
    for i in range(len(rows)):
        lines.append("L{0} {1}".format(i + 1, rows[i]))
    return lines
