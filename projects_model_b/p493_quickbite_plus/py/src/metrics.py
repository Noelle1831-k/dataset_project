"""Statistical rollups and the canonical REPORT formatter."""

import domain
import registry


def mean_price(dishes):
    if not dishes:
        return 0
    return sum(dish.price for dish in dishes) // len(dishes)


def median_price(dishes):
    """Lower median for even counts, avoiding any rounding ambiguity."""
    if not dishes:
        return 0
    ordered = sorted(dish.price for dish in dishes)
    return ordered[(len(ordered) - 1) // 2]


def p90_rating(dishes):
    """Nearest-rank 90th percentile over non-negative integer ratings."""
    if not dishes:
        return 0
    ordered = sorted(dish.rating for dish in dishes)
    index = (9 * len(ordered) + 9) // 10 - 1
    return ordered[index]


def top_cuisine(dishes):
    counts = registry.cuisine_counts(dishes)
    if not counts:
        return "-"
    best = min(counts, key=lambda name: (-counts[name], name))
    return best


def top_value_dish(dishes):
    if not dishes:
        return "-"
    best = min(dishes, key=lambda dish: (-dish.value(), dish.id))
    return best.id


def report_lines(reg, journal):
    dishes = reg.ordered_dishes()
    active = len([dish for dish in dishes if dish.active == 1])
    premium = len([dish for dish in dishes if domain.is_premium(dish)])
    line = ("REPORT dishes=%d active=%d plans=%d premium=%d avg_price=%d "
            "median_price=%d p90_rating=%d top_cuisine=%s top_value=%s "
            "mutations=%d rollbacks=%d commands=%d") % (
                len(dishes), active, reg.plan_count(), premium,
                mean_price(dishes), median_price(dishes), p90_rating(dishes),
                top_cuisine(dishes), top_value_dish(dishes),
                reg.mutations, journal.rollbacks(), reg.commands)
    return [line]
