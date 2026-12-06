"""Catalog write operations. Every accepted mutation is journaled for UNDO."""

import history
import parser
import store


def _fail(code):
    return False, code, None


def add_product(state, tokens):
    if not parser.require_arity(tokens, 7):
        return _fail("ERR ARGS")
    pid, name, category = tokens[1], tokens[2], tokens[3]
    price, err = parser.parse_bounded(tokens[4], 0, parser.MAX_PRICE)
    if err is not None:
        return _fail(err)
    rating, err = parser.parse_bounded(tokens[5], 0, parser.MAX_RATING)
    if err is not None:
        return _fail(err)
    stock, err = parser.parse_bounded(tokens[6], 0, parser.MAX_STOCK)
    if err is not None:
        return _fail(err)
    if store.has_product(state, pid):
        return _fail("ERR DUP")
    product = store.make_product(pid, name, category, price, rating, stock)
    history.record(state, "ADD", pid, None)
    store.put_product(state, pid, product)
    return True, None, {"id": pid}


def apply_review(state, tokens):
    if not parser.require_arity(tokens, 3):
        return _fail("ERR ARGS")
    pid = tokens[1]
    product = store.get_product(state, pid)
    if product is None:
        return _fail("ERR NOTFOUND")
    stars, err = parser.parse_stars(tokens[2])
    if err is not None:
        return _fail(err)
    history.record(state, "REVIEW", pid, store.clone_product(product))
    product["reviews"] += 1
    product["review_sum"] += stars
    return True, None, {
        "id": pid,
        "reviews": product["reviews"],
        "avg": store.review_avg_bp(product),
    }


def apply_offer(state, tokens):
    if not parser.require_arity(tokens, 4):
        return _fail("ERR ARGS")
    pid, retailer = tokens[1], tokens[2]
    product = store.get_product(state, pid)
    if product is None:
        return _fail("ERR NOTFOUND")
    price, err = parser.parse_bounded(tokens[3], 0, parser.MAX_PRICE)
    if err is not None:
        return _fail(err)
    history.record(state, "OFFER", pid, store.clone_product(product))
    product["offers"][retailer] = price
    return True, None, {
        "id": pid,
        "retailer": retailer,
        "best": store.best_price(product),
        "spread": store.worst_price(product) - store.best_price(product),
    }


def apply_update(state, tokens):
    if not parser.require_arity(tokens, 4):
        return _fail("ERR ARGS")
    pid, field, text = tokens[1], tokens[2], tokens[3]
    product = store.get_product(state, pid)
    if product is None:
        return _fail("ERR NOTFOUND")
    if field == "price":
        value, err = parser.parse_bounded(text, 0, parser.MAX_PRICE)
    elif field == "rating":
        value, err = parser.parse_bounded(text, 0, parser.MAX_RATING)
    elif field == "stock":
        value, err = parser.parse_bounded(text, 0, parser.MAX_STOCK)
    elif field == "name" or field == "category":
        value, err = text, None
    else:
        return _fail("ERR FIELD")
    if err is not None:
        return _fail(err)
    history.record(state, "UPDATE", pid, store.clone_product(product))
    product[field] = value
    return True, None, {"id": pid, "field": field, "value": value}


def apply_delete(state, tokens):
    if not parser.require_arity(tokens, 2):
        return _fail("ERR ARGS")
    pid = tokens[1]
    product = store.get_product(state, pid)
    if product is None:
        return _fail("ERR NOTFOUND")
    history.record(state, "DEL", pid, store.clone_product(product))
    store.drop_product(state, pid)
    return True, None, {"id": pid}
