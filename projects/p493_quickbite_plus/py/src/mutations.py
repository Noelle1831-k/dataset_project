"""Create / order / cancel state transitions with invariant checks.

Every function returns (error_code, output_line, payload). The payload is the
record a caller may need for undo bookkeeping; it is None for plain creates.
"""

from parser import check_int, check_mode, valid_token
from store import Dish, Order, Restaurant, User

DELIVERY_FEE = 250
DELIVERY_FREE_LIMIT = 2000


def add_restaurant(store, toks):
    if not valid_token(toks[1]) or not valid_token(toks[2]) or not valid_token(toks[3]):
        return ("BAD_ID", "", None)
    err, rating = check_int(toks[4], 0, 5000)
    if err is not None:
        return (err, "", None)
    err, capacity = check_int(toks[5], 1, 999)
    if err is not None:
        return (err, "", None)
    if store.restaurant(toks[1]) is not None:
        return ("DUP", "", None)
    store.restaurants.append(Restaurant(toks[1], toks[2], toks[3], rating, capacity))
    return (None, "OK RESTAURANT " + toks[1], None)


def add_dish(store, toks):
    if not valid_token(toks[1]) or not valid_token(toks[2]) or not valid_token(toks[3]):
        return ("BAD_ID", "", None)
    err, price = check_int(toks[4], 1, 99999)
    if err is not None:
        return (err, "", None)
    err, prep = check_int(toks[5], 1, 600)
    if err is not None:
        return (err, "", None)
    err, score = check_int(toks[6], 0, 100)
    if err is not None:
        return (err, "", None)
    if store.dish(toks[1]) is not None:
        return ("DUP", "", None)
    if store.restaurant(toks[2]) is None:
        return ("NO_RESTAURANT", "", None)
    store.dishes.append(Dish(toks[1], toks[2], toks[3], price, score, prep))
    return (None, "OK DISH " + toks[1], None)


def add_user(store, toks):
    if not valid_token(toks[1]) or not valid_token(toks[2]) or not valid_token(toks[3]):
        return ("BAD_ID", "", None)
    err, budget = check_int(toks[4], 0, 1000000)
    if err is not None:
        return (err, "", None)
    if store.user(toks[1]) is not None:
        return ("DUP", "", None)
    store.users.append(User(toks[1], toks[2], toks[3], budget))
    return (None, "OK USER " + toks[1], None)


def place_order(store, toks):
    if not valid_token(toks[1]) or not valid_token(toks[2]) or not valid_token(toks[3]):
        return ("BAD_ID", "", None)
    err, qty = check_int(toks[4], 1, 99)
    if err is not None:
        return (err, "", None)
    mode = check_mode(toks[5])
    if mode is None:
        return ("BAD_NUM", "", None)
    if store.order(toks[1]) is not None:
        return ("DUP", "", None)
    user = store.user(toks[2])
    if user is None:
        return ("NO_USER", "", None)
    dish = store.dish(toks[3])
    if dish is None:
        return ("NO_DISH", "", None)
    house = store.restaurant(dish.rid)
    if house is None:
        return ("NO_RESTAURANT", "", None)
    if store.active_at(house.rid) >= house.capacity:
        return ("CAPACITY", "", None)
    subtotal = dish.price * qty
    fee = 0
    if mode == "DELIVERY":
        fee = DELIVERY_FEE if subtotal < DELIVERY_FREE_LIMIT else 0
    record = Order(toks[1], user.uid, dish.did, house.rid, qty, mode, subtotal, fee)
    store.orders.append(record)
    store.orders_placed += 1
    line = "OK ORDER %s %d %d %d" % (record.oid, subtotal, fee, record.total)
    return (None, line, record)


def cancel_order(store, toks):
    if not valid_token(toks[1]):
        return ("BAD_ID", "", None)
    record = store.order(toks[1])
    if record is None:
        return ("NO_ORDER", "", None)
    store.drop_order(record.oid)
    store.orders_cancelled += 1
    return (None, "OK CANCEL %s %d" % (record.oid, record.total), record)
