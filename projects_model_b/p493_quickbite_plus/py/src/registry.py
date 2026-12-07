"""Indexed catalog repository with snapshot capture and aggregate counters."""

import domain


class Registry:
    """Primary key indexes for dishes and user meal plans."""

    def __init__(self):
        self.dishes = {}
        self.plans = {}
        self.commands = 0
        self.mutations = 0

    def add(self, dish):
        if dish.id in self.dishes:
            return False
        self.dishes[dish.id] = dish
        self.mutations += 1
        return True

    def get(self, dish_id):
        return self.dishes.get(dish_id)

    def remove(self, dish_id):
        dish = self.dishes.pop(dish_id, None)
        if dish is not None:
            self.mutations += 1
        return dish

    def set_plan(self, plan):
        self.plans[plan.user] = plan
        self.mutations += 1

    def active_dishes(self):
        return [dish for dish in self.dishes.values() if dish.active == 1]

    def ordered_dishes(self):
        return [self.dishes[key] for key in sorted(self.dishes)]

    def dish_count(self):
        return len(self.dishes)

    def plan_count(self):
        return len(self.plans)

    def capture(self):
        """Copy live entities so later edits cannot mutate an old snapshot."""
        return {
            "dishes": [dish.clone() for dish in self.ordered_dishes()],
            "plans": [self.plans[key].clone() for key in sorted(self.plans)],
        }

    def restore(self, snapshot):
        """Replace indexes from a previously captured snapshot."""
        self.dishes = {dish.id: dish.clone() for dish in snapshot["dishes"]}
        self.plans = {plan.user: plan.clone() for plan in snapshot["plans"]}


def cuisine_counts(dishes):
    """Return deterministic cuisine frequencies used by reports."""
    counts = {}
    for dish in dishes:
        counts[dish.cuisine] = counts.get(dish.cuisine, 0) + 1
    return counts
