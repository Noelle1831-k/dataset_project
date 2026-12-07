"""Indexed repositories and aggregate counters for MenuExpress entities."""
from collections import defaultdict


class Repository:
    """In-memory entity store with restaurant-to-dish indexing."""

    def __init__(self):
        self.restaurants = {}
        self.dishes = {}
        self.menus = {}
        self.rid_dishes = defaultdict(list)

    def add_restaurant(self, restaurant):
        """Insert a restaurant and initialize its dish index."""
        self.restaurants[restaurant.rid] = restaurant
        if restaurant.rid not in self.rid_dishes:
            self.rid_dishes[restaurant.rid] = []

    def get_restaurant(self, rid):
        """Look up a restaurant by id."""
        return self.restaurants.get(rid)

    def add_dish(self, dish):
        """Insert a dish and append it to its restaurant index."""
        self.dishes[dish.did] = dish
        self.rid_dishes[dish.rid].append(dish.did)

    def get_dish(self, did):
        """Look up a dish by id."""
        return self.dishes.get(did)

    def dishes_for(self, rid):
        """Return dishes in stable insertion order."""
        return [self.dishes[did] for did in self.rid_dishes.get(rid, [])
                if did in self.dishes]

    def add_menu(self, menu):
        """Insert a personalized menu."""
        self.menus[menu.mid] = menu

    def get_menu(self, mid):
        """Look up a menu by id."""
        return self.menus.get(mid)

    def remove_restaurant(self, rid):
        """Remove a restaurant together with its indexed dishes."""
        self.restaurants.pop(rid, None)
        for did in list(self.rid_dishes.pop(rid, [])):
            self.dishes.pop(did, None)

    def remove_dish(self, did):
        """Remove a dish and detach it from the restaurant index."""
        dish = self.dishes.pop(did, None)
        if dish is not None and dish.rid in self.rid_dishes:
            ids = self.rid_dishes[dish.rid]
            if did in ids:
                ids.remove(did)

    def remove_menu(self, mid):
        """Remove a menu by id."""
        self.menus.pop(mid, None)

    def all_menus(self):
        """Return every menu for filtering and reporting."""
        return list(self.menus.values())

    def counts(self):
        """Return aggregate entity counts as a tuple."""
        return len(self.restaurants), len(self.dishes), len(self.menus)
