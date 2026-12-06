"""Read-only scans: menu presentation rows and tag filtering."""

import parser
import store


def line_rows(st, menu):
    rows = []
    for line in menu["lines"]:
        dish = store.find_dish(st, line["did"])
        if dish is None:
            continue
        rows.append({"did": line["did"], "name": dish["name"],
                     "qty": line["qty"], "price": dish["price"],
                     "total": dish["price"] * line["qty"]})
    return rows


def sort_rows(rows):
    rows.sort(key=lambda row: (-row["price"], row["did"]))
    return rows


def render_menu(st, menu):
    rows = sort_rows(line_rows(st, menu))
    out = []
    items = 0
    subtotal = 0
    for row in rows:
        out.append("ITEM %s %s %d %d %d" % (row["did"], row["name"],
                                            row["qty"], row["price"],
                                            row["total"]))
        items += row["qty"]
        subtotal += row["total"]
    out.append("TOTAL %s %s %d %d %d" % (menu["id"], menu["rid"],
                                          len(rows), items, subtotal))
    return "\n".join(out)


def dishes_of_rest(st, rid):
    picked = []
    for dish in st["dish"]:
        if dish["rid"] == rid:
            picked.append(dish)
    return picked


def dishes_with_tag(st, rid, tag):
    picked = []
    for dish in st["dish"]:
        if dish["rid"] == rid and dish["tag"] == tag:
            picked.append(dish)
    return picked


def cmd_menu_show(st, hist, args):
    if len(args) != 1:
        return "ERR ARGS"
    mid = args[0]
    if not parser.valid_id(mid):
        return "ERR BAD_ID"
    menu = store.find_menu(st, mid)
    if menu is None:
        return "ERR NO_MENU"
    return render_menu(st, menu)
