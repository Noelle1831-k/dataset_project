"""Create, update and advance state transitions with invariant checks."""

from parser import MAX_PRICE, MAX_STOCK, is_word
from store import find_product, product_count
from history import record_snapshot


def add_product(store, product_id, name, category, cost, price, stock):
    if not is_word(product_id) or not is_word(name) or not is_word(category):
        return "ERR_WORD"
    if find_product(store, product_id) >= 0:
        return "ERR_DUPLICATE"
    if product_count(store) >= store["capacity"]:
        return "ERR_CAPACITY"
    purchase = cost * stock
    if purchase > store["cash"]:
        return "ERR_FUNDS"
    record_snapshot(store)
    store["cash"] -= purchase
    store["products"].append({
        "id": product_id,
        "name": name,
        "category": category,
        "cost": cost,
        "price": price,
        "stock": stock,
        "promo": 0,
        "sold": 0,
        "revenue": 0,
    })
    return ""


def update_product(store, product_id, price, stock, promo):
    index = find_product(store, product_id)
    if index < 0:
        return "ERR_NOT_FOUND"
    product = store["products"][index]
    extra = stock - product["stock"]
    purchase = 0
    if extra > 0:
        purchase = extra * product["cost"]
        if purchase > store["cash"]:
            return "ERR_FUNDS"
    record_snapshot(store)
    store["cash"] -= purchase
    product["price"] = price
    product["stock"] = stock
    product["promo"] = promo
    return ""


def delete_product(store, product_id):
    index = find_product(store, product_id)
    if index < 0:
        return "ERR_NOT_FOUND"
    record_snapshot(store)
    del store["products"][index]
    return ""


def advance_days(store, days):
    record_snapshot(store)
    sold_total = 0
    revenue_total = 0
    fees_total = 0
    day = 1
    while day <= days:
        index = 0
        for product in store["products"]:
            if product["stock"] <= 0:
                index += 1
                continue
            eff = (product["price"] * (10000 - product["promo"])) // 10000
            if eff < 1:
                eff = 1
            demand = 2 + (product["cost"] * 10) // eff
            demand += product["promo"] // 1000
            demand += (day + index) % 3
            sold = demand if demand < product["stock"] else product["stock"]
            revenue = eff * sold
            product["stock"] -= sold
            product["sold"] += sold
            product["revenue"] += revenue
            store["cash"] += revenue
            sold_total += sold
            revenue_total += revenue
            index += 1
        fee = store["fee"]
        store["cash"] -= fee
        store["fees"] += fee
        fees_total += fee
        day += 1
    return {
        "sold": sold_total,
        "revenue": revenue_total,
        "fees": fees_total,
    }
