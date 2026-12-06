"""Product catalog container and pure accessors shared by every Python module."""


def create_store():
    """Mutable engine state: id -> product map plus an undo journal."""
    return {"products": {}, "history": []}


def make_product(pid, name, category, price, rating, stock):
    return {
        "id": pid,
        "name": name,
        "category": category,
        "price": price,
        "rating": rating,
        "stock": stock,
        "reviews": 0,
        "review_sum": 0,
        "offers": {},
    }


def has_product(store, pid):
    return pid in store["products"]


def get_product(store, pid):
    return store["products"].get(pid)


def put_product(store, pid, product):
    store["products"][pid] = product


def drop_product(store, pid):
    if pid in store["products"]:
        del store["products"][pid]
        return True
    return False


def clone_product(product):
    """Deep copy: offers is the only nested container and undo must not alias it."""
    copy = dict(product)
    copy["offers"] = dict(product["offers"])
    return copy


def best_price(product):
    best = product["price"]
    for price in product["offers"].values():
        if price < best:
            best = price
    return best


def worst_price(product):
    worst = product["price"]
    for price in product["offers"].values():
        if price > worst:
            worst = price
    return worst


def offer_count(product):
    return len(product["offers"])


def review_avg_bp(product):
    if product["reviews"] <= 0:
        return 0
    return (product["review_sum"] * 10000) // (product["reviews"] * 5)


def effective_rating(product):
    if product["reviews"] <= 0:
        return product["rating"]
    return (product["rating"] + review_avg_bp(product)) // 2
