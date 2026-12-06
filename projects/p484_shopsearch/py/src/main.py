"""ShopSearch CLI entry point: stdin line router and deterministic formatter."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def out(text):
    print(text)


def run_command(state, tokens):
    command = tokens[0]
    if command == "ADD":
        ok, code, payload = mutations.add_product(state, tokens)
        if ok:
            out("OK ADD " + payload["id"])
        else:
            out(code)
    elif command == "REVIEW":
        ok, code, payload = mutations.apply_review(state, tokens)
        if ok:
            out("OK REVIEW {} {} {}".format(payload["id"], payload["reviews"], payload["avg"]))
        else:
            out(code)
    elif command == "OFFER":
        ok, code, payload = mutations.apply_offer(state, tokens)
        if ok:
            out("OK OFFER {} {} {} {}".format(
                payload["id"], payload["retailer"], payload["best"], payload["spread"]))
        else:
            out(code)
    elif command == "UPDATE":
        ok, code, payload = mutations.apply_update(state, tokens)
        if ok:
            out("OK UPDATE {} {} {}".format(payload["id"], payload["field"], payload["value"]))
        else:
            out(code)
    elif command == "DEL":
        ok, code, payload = mutations.apply_delete(state, tokens)
        if ok:
            out("OK DEL " + payload["id"])
        else:
            out(code)
    elif command == "UNDO":
        entry = history.undo(state)
        if entry is None:
            out("ERR EMPTY")
        else:
            out("OK UNDO {} {}".format(entry["action"], entry["id"]))
    elif command == "SEARCH":
        if not parser.require_arity(tokens, 2):
            out("ERR ARGS")
            return
        pool = ranking.search_order(query.search(state, tokens[1]))
        out("RESULT {}".format(len(pool)))
        for product in pool:
            out("{} {} {} {} {}".format(
                product["id"], product["name"], product["category"],
                store.best_price(product), store.effective_rating(product)))
    elif command == "FILTER":
        run_filter(state, tokens)
    elif command == "TOP":
        run_top(state, tokens)
    elif command == "STATS":
        if not parser.require_arity(tokens, 2):
            out("ERR ARGS")
            return
        out(analytics.stats_line(state, tokens[1]))
    elif command == "OFFERS":
        run_offers(state, tokens)
    else:
        out("ERR CMD")


def run_filter(state, tokens):
    if not parser.require_arity(tokens, 5):
        out("ERR ARGS")
        return
    min_price, err = parser.parse_bounded(tokens[2], 0, parser.MAX_PRICE)
    if err is not None:
        out(err)
        return
    max_price, err = parser.parse_bounded(tokens[3], 0, parser.MAX_PRICE)
    if err is not None:
        out(err)
        return
    min_rating, err = parser.parse_bounded(tokens[4], 0, parser.MAX_RATING)
    if err is not None:
        out(err)
        return
    if max_price < min_price:
        out("ERR RANGE")
        return
    pool = ranking.filter_order(
        query.filter_range(state, tokens[1], min_price, max_price, min_rating))
    out("RESULT {}".format(len(pool)))
    for product in pool:
        out("{} {} {} {}".format(
            product["id"], store.best_price(product),
            store.effective_rating(product), product["category"]))


def run_top(state, tokens):
    if not parser.require_arity(tokens, 3):
        out("ERR ARGS")
        return
    limit, err = parser.parse_bounded(tokens[1], 1, 100)
    if err is not None:
        out(err)
        return
    pool = ranking.top_products(state, limit, tokens[2])
    out("RESULT {}".format(len(pool)))
    rank = 1
    for product in pool:
        out("{} {} {}".format(rank, product["id"], ranking.composite_score(product)))
        rank += 1


def run_offers(state, tokens):
    if not parser.require_arity(tokens, 2):
        out("ERR ARGS")
        return
    product = store.get_product(state, tokens[1])
    if product is None:
        out("ERR NOTFOUND")
        return
    rows = query.offer_rows(product)
    out("RESULT {}".format(len(rows)))
    for retailer, price in rows:
        out("{} {}".format(retailer, price))


def main():
    state = store.create_store()
    for raw in sys.stdin:
        tokens = parser.split_tokens(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        run_command(state, tokens)
    return 0


if __name__ == "__main__":
    sys.exit(main())
