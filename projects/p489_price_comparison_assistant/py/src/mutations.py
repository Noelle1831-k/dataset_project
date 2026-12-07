"""State transitions for offers plus validation of numeric fields."""

from store import Offer
from parser import is_ident

FIELD_MAP = {
    "base": "base",
    "ship": "ship",
    "coupon": "coupon",
    "stock": "stock",
    "rating": "rating",
}

BASE_LOW, BASE_HIGH = 1, 99999999
SHIP_LOW, SHIP_HIGH = 0, 9999999
COUPON_LOW, COUPON_HIGH = 0, 9000
STOCK_LOW, STOCK_HIGH = 0, 100000
RATING_LOW, RATING_HIGH = 0, 500


def snapshot(offer):
    """Plain dict copy used by the undo log."""
    return {
        "oid": offer.oid,
        "product": offer.product,
        "retailer": offer.retailer,
        "base": offer.base,
        "ship": offer.ship,
        "coupon": offer.coupon,
        "stock": offer.stock,
        "rating": offer.rating,
    }


def restore(snap):
    """Rebuild an Offer from a snapshot dict."""
    return Offer(snap["oid"], snap["product"], snap["retailer"], snap["base"],
                 snap["ship"], snap["coupon"], snap["stock"], snap["rating"])


def field_limits(field):
    if field == "base":
        return BASE_LOW, BASE_HIGH
    if field == "ship":
        return SHIP_LOW, SHIP_HIGH
    if field == "coupon":
        return COUPON_LOW, COUPON_HIGH
    if field == "stock":
        return STOCK_LOW, STOCK_HIGH
    if field == "rating":
        return RATING_LOW, RATING_HIGH
    return None


def create_offer(store, args):
    """ADD handler. Returns (record, error) with record None on failure."""
    if len(args) != 8:
        return None, "BAD_ARG"
    oid = args[0]
    product = args[1]
    retailer = args[2]
    if not is_ident(oid) or not is_ident(product) or not is_ident(retailer):
        return None, "BAD_ARG"
    try:
        base = int(args[3])
        ship = int(args[4])
        coupon = int(args[5])
        stock = int(args[6])
        rating = int(args[7])
    except ValueError:
        return None, "BAD_ARG"
    if base < BASE_LOW or base > BASE_HIGH:
        return None, "BAD_ARG"
    if ship < SHIP_LOW or ship > SHIP_HIGH:
        return None, "BAD_ARG"
    if coupon < COUPON_LOW or coupon > COUPON_HIGH:
        return None, "BAD_ARG"
    if stock < STOCK_LOW or stock > STOCK_HIGH:
        return None, "BAD_ARG"
    if rating < RATING_LOW or rating > RATING_HIGH:
        return None, "BAD_ARG"
    offer = Offer(oid, product, retailer, base, ship, coupon, stock, rating)
    if store.get(oid) is not None:
        return None, "DUP_ID"
    if store.full():
        return None, "TOO_MANY"
    store.put(offer)
    return {"kind": "add", "id": oid, "before": None, "after": snapshot(offer)}, None


def set_field(store, args):
    """OFFER handler: change one numeric field in place."""
    if len(args) != 3:
        return None, "BAD_ARG"
    oid = args[0]
    offer = store.get(oid)
    if offer is None:
        return None, "NO_ID"
    field = args[1]
    if field not in FIELD_MAP:
        return None, "BAD_FIELD"
    low, high = field_limits(field)
    try:
        value = int(args[2])
    except ValueError:
        return None, "BAD_ARG"
    if value < low or value > high:
        return None, "BAD_ARG"
    before = snapshot(offer)
    if field == "base":
        offer.base = value
    elif field == "ship":
        offer.ship = value
    elif field == "coupon":
        offer.coupon = value
    elif field == "stock":
        offer.stock = value
    else:
        offer.rating = value
    return {"kind": "update", "id": oid, "before": before,
            "after": snapshot(offer)}, None


def replace_fields(store, args):
    """UPDATE handler: bulk replace the five numeric fields."""
    if len(args) != 6:
        return None, "BAD_ARG"
    oid = args[0]
    offer = store.get(oid)
    if offer is None:
        return None, "NO_ID"
    try:
        base = int(args[1])
        ship = int(args[2])
        coupon = int(args[3])
        stock = int(args[4])
        rating = int(args[5])
    except ValueError:
        return None, "BAD_ARG"
    if base < BASE_LOW or base > BASE_HIGH:
        return None, "BAD_ARG"
    if ship < SHIP_LOW or ship > SHIP_HIGH:
        return None, "BAD_ARG"
    if coupon < COUPON_LOW or coupon > COUPON_HIGH:
        return None, "BAD_ARG"
    if stock < STOCK_LOW or stock > STOCK_HIGH:
        return None, "BAD_ARG"
    if rating < RATING_LOW or rating > RATING_HIGH:
        return None, "BAD_ARG"
    before = snapshot(offer)
    offer.base = base
    offer.ship = ship
    offer.coupon = coupon
    offer.stock = stock
    offer.rating = rating
    return {"kind": "update", "id": oid, "before": before,
            "after": snapshot(offer)}, None


def delete_offer(store, args):
    """DELETE handler: remove and remember the removed row."""
    if len(args) != 1:
        return None, "BAD_ARG"
    oid = args[0]
    offer = store.get(oid)
    if offer is None:
        return None, "NO_ID"
    before = snapshot(offer)
    store.remove(oid)
    return {"kind": "delete", "id": oid, "before": before, "after": None}, None
