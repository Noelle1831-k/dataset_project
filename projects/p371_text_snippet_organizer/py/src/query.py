"""Read paths: point lookup, tag scans and substring search."""

import parser
import ranking
import store


def op_get(st, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    sid = args[0]
    if not parser.valid_id(sid):
        return ["ERR ARG"]
    item = store.get_item(st, sid)
    if item is None:
        return ["ERR NOTFOUND"]
    line = "GET {0} {1} {2} {3} {4} {5}".format(
        item["id"], item["tag"], item["lang"], item["chars"], item["score"], item["desc"]
    )
    return [line]


def collect_tag(st, tag):
    if tag == "*":
        return store.list_items(st, "*")
    if not parser.valid_tag(tag):
        return None
    return store.list_items(st, tag)


def op_search(st, args):
    if len(args) == 0:
        return ["ERR SYNTAX"]
    text = " ".join(args)
    if not parser.valid_text(text, store.MAX_DESC_LEN):
        return ["ERR ARG"]
    hits = []
    for sid in st["order"]:
        item = st["items"][sid]
        if text in item["desc"]:
            hits.append(item)
    hits = ranking.sort_items(hits)
    lines = ["SEARCH " + str(len(hits))]
    for i in range(len(hits)):
        item = hits[i]
        lines.append("S{0} {1} {2} {3}".format(i + 1, item["id"], item["score"], item["chars"]))
    return lines
