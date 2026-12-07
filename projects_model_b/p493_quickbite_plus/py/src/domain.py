"""Domain entities, constants, builders and integer value policy."""

import lexer

MIN_PRICE = 0
MAX_PRICE = 200000
MIN_RATING = 0
MAX_RATING = 10000
MIN_PREP = 1
MAX_PREP = 180
MAX_COUNT = 12
DELIVERY_FEE = 499
PREMIUM_RATING = 9000
PREMIUM_PRICE = 1500
DISH_FIELDS = ("id", "restaurant", "price", "rating", "prep", "cuisine", "diet")


class Dish:
    """A immutable-by-convention menu record held by the registry."""

    __slots__ = ("id", "restaurant", "price", "rating", "prep", "cuisine", "diet", "active")

    def __init__(self, dish_id, restaurant, price, rating, prep, cuisine, diet, active=1):
        self.id = dish_id
        self.restaurant = restaurant
        self.price = price
        self.rating = rating
        self.prep = prep
        self.cuisine = cuisine
        self.diet = diet
        self.active = active

    def value(self):
        """Exact non-negative value density used by search and planning."""
        return (self.rating * 100000) // (self.price + 250 * self.prep + 1)

    def clone(self):
        return Dish(self.id, self.restaurant, self.price, self.rating,
                    self.prep, self.cuisine, self.diet, self.active)

    def render(self, rank=-1):
        prefix = "RESULT rank=%d " % rank if rank >= 0 else ""
        return ("%sid=%s restaurant=%s price=%d rating=%d prep=%d "
                "cuisine=%s diet=%s active=%d value=%d") % (
                    prefix, self.id, self.restaurant, self.price, self.rating,
                    self.prep, self.cuisine, self.diet, self.active, self.value())


class Plan:
    """A saved user meal kit selected under a hard integer budget."""

    __slots__ = ("user", "items", "spend", "fee", "total", "value", "mode")

    def __init__(self, user, items, spend, fee, mode, value):
        self.user = user
        self.items = list(items)
        self.spend = spend
        self.fee = fee
        self.total = spend + fee
        self.value = value
        self.mode = mode

    def clone(self):
        return Plan(self.user, self.items, self.spend, self.fee, self.mode, self.value)


def build_dish(pairs):
    """Construct a new active dish or return None for any bad scalar."""
    if not lexer.require_keys(pairs, DISH_FIELDS):
        return None
    dish_id = lexer.decode_token(pairs["id"], 1, 16)
    restaurant = lexer.decode_token(pairs["restaurant"], 1, 20)
    cuisine = lexer.decode_token(pairs["cuisine"], 1, 20)
    diet = lexer.decode_token(pairs["diet"], 1, 20)
    price = lexer.decode_int(pairs["price"], MIN_PRICE, MAX_PRICE)
    rating = lexer.decode_int(pairs["rating"], MIN_RATING, MAX_RATING)
    prep = lexer.decode_int(pairs["prep"], MIN_PREP, MAX_PREP)
    if None in (dish_id, restaurant, cuisine, diet, price, rating, prep):
        return None
    return Dish(dish_id, restaurant, price, rating, prep, cuisine, diet, 1)


def is_premium(dish):
    """High-quality, affordable dishes trigger the visible premium count."""
    return dish.active == 1 and dish.rating >= PREMIUM_RATING and dish.price <= PREMIUM_PRICE
