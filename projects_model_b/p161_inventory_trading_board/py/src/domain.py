"""Domain constants, entity builders and numeric invariant helpers."""

INITIAL_BALANCE = 100000
FEE_BPS = 250
MAX_QTY = 1000
MAX_PRICE = 100000000
MIN_PRICE = 1
RATING_MIN = 1
RATING_MAX = 5
FILTER_DEFAULT_LIMIT = 5
FILTER_MAX_LIMIT = 50
MAX_PLAYERS = 64
MAX_LISTINGS = 128
MAX_JOURNAL = 256


def make_player(pid, flair):
    # A trader starts with the fixed opening purse and no ratings.
    return {
        "id": pid,
        "flair": flair,
        "balance": INITIAL_BALANCE,
        "rating_sum": 0,
        "rating_count": 0,
    }


def make_listing(lid, seller, item, cat, qty, price):
    return {
        "id": lid,
        "seller": seller,
        "item": item,
        "cat": cat,
        "qty": qty,
        "price": price,
    }


def valid_qty(qty):
    return qty is not None and MIN_PRICE <= qty <= MAX_QTY


def valid_price(price):
    return price is not None and MIN_PRICE <= price <= MAX_PRICE


def trade_cost(price, qty):
    # Exact positive integer product, always below 2**53 for JS parity.
    return price * qty


def trade_fee(cost):
    # Floor of a non-negative basis-point fee; never a float operation.
    return cost * FEE_BPS // 10000


def is_valid_score(score):
    return score is not None and RATING_MIN <= score <= RATING_MAX


def category_matches(wanted, actual):
    # "*" is the board-wide wildcard category.
    return wanted == "*" or wanted == actual
