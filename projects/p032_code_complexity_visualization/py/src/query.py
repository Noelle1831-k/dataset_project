"""Detail view and sorted child queries."""

import parser
import ranking
import store


def show(state, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    ident = parser.parse_int(tokens[1])
    if ident is None:
        return ["ERR SYNTAX"]
    if ident < 1 or ident > 1000000:
        return ["ERR VALUE"]
    item = store.get_item(state, ident)
    if item is None:
        return ["ERR NOT_FOUND"]
    parent = "-" if item["parent"] == 0 else str(item["parent"])
    depth = store.depth_of(state, ident)
    lines = ["ITEM %d %s %s %d %d %d %d %d %s" % (
        ident, parent, item["name"], item["loc"], item["cc"], item["dup"],
        depth, ranking.score(state, item), ranking.risk(state, item))]
    child_ids = store.children_of(state, ident)
    child_ids.sort(key=lambda child: (-ranking.score(state, store.get_item(state, child)),
                                      child))
    for child in child_ids:
        lines.append("CHILD %d %s %d" % (
            child, store.get_item(state, child)["name"],
            ranking.score(state, store.get_item(state, child))))
    lines.append("END")
    return lines
