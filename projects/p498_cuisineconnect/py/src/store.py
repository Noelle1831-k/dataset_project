"""Entity containers, lookup indexes and the integer pricing model."""

MAX_CUSTOMS = 3
MAX_LINES = 5

CUSTOM_TABLE = {
    "EXTRA": (120, 4),
    "LESS": (-80, -2),
    "SPICY": (60, 1),
    "NOSALT": (0, 0),
}

DIETS = ["VEG", "VEGAN", "GF", "HALAL", "NONE"]
MODES = ["DELIVERY", "PICKUP"]
FEE_NUM = 15
FEE_DEN = 100
PREP_FLOOR = 5


class Restaurant:
    def __init__(self, rid, name, capacity, prep):
        self.id = rid
        self.name = name
        self.capacity = capacity
        self.prep = prep


class Dish:
    def __init__(self, did, rid, name, price, prep, diet):
        self.id = did
        self.rid = rid
        self.name = name
        self.price = price
        self.prep = prep
        self.diet = diet


class Order:
    def __init__(self, oid, rid, slot, mode, lines):
        self.id = oid
        self.rid = rid
        self.slot = slot
        self.mode = mode
        self.lines = lines
        self.customs = []
        self.status = "NEW"

    def copy(self):
        clone = Order(self.id, self.rid, self.slot, self.mode, [])
        for dish_id, qty in self.lines:
            clone.lines.append((dish_id, qty))
        clone.customs = list(self.customs)
        clone.status = self.status
        return clone


class Store:
    def __init__(self):
        self.restaurants = {}
        self.dishes = {}
        self.orders = {}

    def sorted_restaurants(self):
        return [self.restaurants[k] for k in sorted(self.restaurants)]

    def sorted_dishes(self, rid):
        ids = [k for k in sorted(self.dishes) if self.dishes[k].rid == rid]
        return [self.dishes[k] for k in ids]

    def sorted_orders(self):
        return [self.orders[k] for k in sorted(self.orders)]

    def slot_load(self, rid, slot, skip_oid):
        """Count live orders occupying one restaurant slot."""
        load = 0
        for key in sorted(self.orders):
            order = self.orders[key]
            if order.id == skip_oid:
                continue
            if order.rid != rid or order.slot != slot:
                continue
            if order.status == "CANCELED":
                continue
            load += 1
        return load

    def dish_revenue(self, rid):
        """Aggregate units and net subtotal per dish over live orders."""
        units = {}
        money = {}
        for key in sorted(self.dishes):
            dish = self.dishes[key]
            if dish.rid == rid:
                units[dish.id] = 0
                money[dish.id] = 0
        for key in sorted(self.orders):
            order = self.orders[key]
            if order.rid != rid or order.status == "CANCELED":
                continue
            for dish_id, qty in order.lines:
                if dish_id not in units:
                    continue
                units[dish_id] += qty
                money[dish_id] += self.dishes[dish_id].price * qty
        return units, money


def order_units(order):
    total = 0
    for _dish_id, qty in order.lines:
        total += qty
    return total


def custom_cents(order):
    cents = 0
    for code in order.customs:
        cents += CUSTOM_TABLE[code][0]
    return cents


def custom_prep(order):
    delta = 0
    for code in order.customs:
        delta += CUSTOM_TABLE[code][1]
    return delta


def order_subtotal(store, order):
    base = 0
    for dish_id, qty in order.lines:
        base += store.dishes[dish_id].price * qty
    value = base + custom_cents(order) * order_units(order)
    if value < 0:
        return 0
    return value


def order_fee(store, order):
    if order.mode == "PICKUP":
        return 0
    return (order_subtotal(store, order) * FEE_NUM) // FEE_DEN


def order_total(store, order):
    return order_subtotal(store, order) + order_fee(store, order)


def order_prep(store, order):
    worst = 0
    for dish_id, _qty in order.lines:
        if store.dishes[dish_id].prep > worst:
            worst = store.dishes[dish_id].prep
    value = worst + custom_prep(order)
    if value < PREP_FLOOR:
        return PREP_FLOOR
    return value
