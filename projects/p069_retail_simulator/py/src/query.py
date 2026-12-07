"""Filtering, substring search, listing and top-query orchestration."""

from parser import MAX_PRICE, is_word, parse_int
from store import effective_price, product_profit
from ranking import top_products
from analytics import format_stats


def format_row(product):
    return (
        "P id={0} name={1} category={2} stock={3} price={4} eff={5} "
        "promo={6} sold={7} revenue={8} profit={9}"
    ).format(
        product["id"], product["name"], product["category"], product["stock"],
        product["price"], effective_price(product), product["promo"],
        product["sold"], product["revenue"], product_profit(product),
    )


def select_rows(store, category="*", max_price=-1):
    rows = []
    for product in store["products"]:
        if category != "*" and product["category"] != category:
            continue
        if max_price >= 0 and product["price"] > max_price:
            continue
        rows.append(product)
    rows.sort(key=lambda item: item["id"])
    return rows


def search_rows(store, term):
    rows = []
    for product in store["products"]:
        if term in product["id"] or term in product["name"]:
            rows.append(product)
    rows.sort(key=lambda item: item["id"])
    return rows


def run_query(store, args):
    if len(args) == 0:
        return [], "ERR ARG_COUNT"
    mode = args[0]
    if mode == "ALL":
        if len(args) != 1:
            return [], "ERR ARG_COUNT"
        rows = select_rows(store)
        lines = [format_row(row) for row in rows]
        lines.append("DONE count=" + str(len(lines)))
        return lines, ""
    if mode == "FILTER":
        if len(args) != 3:
            return [], "ERR ARG_COUNT"
        category = args[1]
        if category != "*" and not is_word(category):
            return [], "ERR_WORD"
        ceiling, err = parse_int(args[2], -1, MAX_PRICE)
        if err:
            return [], err
        rows = select_rows(store, category, ceiling)
        lines = [format_row(row) for row in rows]
        lines.append("DONE count=" + str(len(lines)))
        return lines, ""
    if mode == "TOP":
        if len(args) < 2 or len(args) > 3:
            return [], "ERR ARG_COUNT"
        count, err = parse_int(args[1], 1, 100)
        if err:
            return [], err
        category = "*"
        if len(args) == 3:
            category = args[2]
            if category != "*" and not is_word(category):
                return [], "ERR_WORD"
        ranked = top_products(store, count, category)
        lines = []
        rank = 1
        for product, profit in ranked:
            lines.append("R rank={0} id={1} profit={2} sold={3}".format(
                rank, product["id"], profit, product["sold"]))
            rank += 1
        lines.append("DONE count=" + str(len(lines)))
        return lines, ""
    if mode == "FIND":
        if len(args) != 2:
            return [], "ERR ARG_COUNT"
        term = args[1]
        if len(term) == 0 or len(term) > 32:
            return [], "ERR_WORD"
        rows = search_rows(store, term)
        lines = [format_row(row) for row in rows]
        lines.append("DONE count=" + str(len(lines)))
        return lines, ""
    if mode == "STATS":
        if len(args) != 1:
            return [], "ERR ARG_COUNT"
        return [format_stats(store)], ""
    return [], "ERR MODE"
