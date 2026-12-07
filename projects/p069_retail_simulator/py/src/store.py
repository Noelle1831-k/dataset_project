"""Store entities, indexed lookup and snapshot primitives."""

MAX_PRODUCTS = 50


def empty_store():
    return {
        "ready": False,
        "cash": 0,
        "capacity": 0,
        "fee": 0,
        "fees": 0,
        "products": [],
        "history": [],
    }


def create_store(cash, capacity, fee):
    state = empty_store()
    state["ready"] = True
    state["cash"] = cash
    state["capacity"] = capacity
    state["fee"] = fee
    return state


def effective_price(product):
    value = (product["price"] * (10000 - product["promo"])) // 10000
    return value if value > 1 else 1


def product_profit(product):
    return product["revenue"] - product["cost"] * product["sold"]


def product_count(store):
    return len(store["products"])


def find_product(store, product_id):
    index = 0
    while index < len(store["products"]):
        if store["products"][index]["id"] == product_id:
            return index
        index += 1
    return -1


def copy_product(product):
    row = {}
    row["id"] = product["id"]
    row["name"] = product["name"]
    row["category"] = product["category"]
    row["cost"] = product["cost"]
    row["price"] = product["price"]
    row["stock"] = product["stock"]
    row["promo"] = product["promo"]
    row["sold"] = product["sold"]
    row["revenue"] = product["revenue"]
    return row


def make_snapshot(store):
    rows = []
    for product in store["products"]:
        rows.append(copy_product(product))
    return {
        "cash": store["cash"],
        "fees": store["fees"],
        "capacity": store["capacity"],
        "fee": store["fee"],
        "products": rows,
    }


def restore_snapshot(store, snap):
    store["cash"] = snap["cash"]
    store["fees"] = snap["fees"]
    store["capacity"] = snap["capacity"]
    store["fee"] = snap["fee"]
    store["products"] = []
    for product in snap["products"]:
        store["products"].append(copy_product(product))
