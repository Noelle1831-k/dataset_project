"""Store mutations: opening, catalog edits, marketing and the sales tick."""

from store import Product, Store, category_factor


class OpError(Exception):
    """A domain rejection that maps to one ERR line."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def op_init(cash, capacity):
    store = Store(cash, capacity)
    return store, ["OK INIT %d %d" % (cash, capacity)]


def op_add(store, sku, name, price, cost, stock, category):
    if store.find(sku) is not None:
        raise OpError("ERR DUP_SKU")
    if stock > store.free_capacity():
        raise OpError("ERR CAPACITY")
    purchase = cost * stock
    if purchase > store.cash:
        raise OpError("ERR NO_CASH")
    store.cash -= purchase
    product = Product(sku, name, price, cost, stock, category)
    store.add(product)
    return ["OK ADD %d %d" % (sku, store.free_capacity())]


def op_price(store, sku, price):
    product = store.find(sku)
    if product is None:
        raise OpError("ERR NO_SKU")
    product.price = price
    return ["OK PRICE %d %d" % (sku, price)]


def op_buy(store, sku, qty):
    product = store.find(sku)
    if product is None:
        raise OpError("ERR NO_SKU")
    if qty > store.free_capacity():
        raise OpError("ERR CAPACITY")
    purchase = product.cost * qty
    if purchase > store.cash:
        raise OpError("ERR NO_CASH")
    store.cash -= purchase
    product.stock += qty
    return ["OK BUY %d %d %d" % (sku, qty, store.cash)]


def op_market(store, budget):
    if budget > store.cash:
        raise OpError("ERR NO_CASH")
    store.cash -= budget
    store.marketing_spent += budget
    store.awareness += budget // 100
    if store.awareness > 200:
        store.awareness = 200
    return ["OK MARKET %d %d" % (budget, store.awareness)]


def demand_for(product, awareness):
    fair = product.cost * 2
    if fair < 1:
        fair = 1
    if product.price <= fair:
        base = 8 + ((fair - product.price) * 20) // fair
    else:
        base = 8 - ((product.price - fair) * 8) // fair
        if base < 0:
            base = 0
    scored = base * category_factor(product.category) // 10
    return scored * (100 + awareness) // 100


def op_step(store):
    units_total = 0
    revenue_total = 0
    for sku in sorted(store.products):
        product = store.products[sku]
        if product.stock <= 0:
            continue
        demand = demand_for(product, store.awareness)
        units = demand if demand < product.stock else product.stock
        if units <= 0:
            continue
        product.stock -= units
        product.sold += units
        revenue = units * product.price
        product.revenue += revenue
        units_total += units
        revenue_total += revenue
    store.turn += 1
    store.cash += revenue_total
    overhead = 100 + store.capacity // 10 + store.turn * 5
    store.cash -= overhead
    store.overhead_paid += overhead
    store.awareness = store.awareness * 4 // 5
    return ["OK STEP %d %d %d %d" % (store.turn, units_total,
                                     revenue_total, store.cash)]
