"""Indexed in-memory repository for password recipes."""

import domain


class Registry:
    """Recipe store with stable id lookup and a global revision counter."""

    def __init__(self):
        self._items = {}
        self.revision = 0

    def exists(self, rid):
        return rid in self._items

    def get(self, rid):
        return self._items.get(rid)

    def put(self, recipe):
        self._items[recipe.rid] = recipe

    def add(self, recipe):
        if recipe.rid in self._items:
            raise ValueError("duplicate recipe")
        self._items[recipe.rid] = recipe

    def delete(self, rid):
        if rid in self._items:
            del self._items[rid]
            return True
        return False

    def all_recipes(self):
        return [self._items[key] for key in sorted(self._items)]

    def size(self):
        return len(self._items)

    def generated_count(self):
        total = 0
        for recipe in self._items.values():
            if recipe.generated:
                total += 1
        return total

    def total_version(self):
        total = 0
        for recipe in self._items.values():
            total += recipe.version
        return total

    def replace_with(self, recipe):
        self._items[recipe.rid] = recipe

    def remove_any(self, rid):
        self._items.pop(rid, None)
