"""Inclusive predicates, deterministic ordering, and top-K projections."""

from lexer import ensure_keys, read_choice, read_int
from domain import MARGIN_SCALE

FILTER_MIN = -1000000000
FILTER_MAX = 1000000000
DEFAULT_LIMIT = 100
MAX_LIMIT = 1000


def metric_value(entity, metric):
    """Resolve the public ranking/filter metric to an integer."""
    if metric == "revenue":
        return entity.revenue
    if metric == "profit":
        return entity.profit
    if metric == "margin":
        return entity.bps
    return entity.revenue - entity.cost


def render_row(entity):
    return ("ROW id=%s revenue=%d cost=%d profit=%d margin_bps=%d grade=%s"
            % (entity.id, entity.revenue, entity.cost, entity.profit,
               entity.bps, entity.grade))


def ordered(entities, sort_key, order):
    """Sort by metric then id; id itself honours the requested order."""
    if sort_key == "id":
        return sorted(entities, key=lambda item: item.id, reverse=(order == "desc"))
    if order == "desc":
        return sorted(entities, key=lambda item: (-metric_value(item, sort_key), item.id))
    return sorted(entities, key=lambda item: (metric_value(item, sort_key), item.id))


def run_filter(registry, params):
    error = ensure_keys(params, {"min_bps", "max_bps", "sort", "order", "limit"})
    if error:
        return [error]
    minimum, error = read_int(params, "min_bps", default=FILTER_MIN,
                              minimum=FILTER_MIN, maximum=FILTER_MAX)
    if error:
        return [error]
    maximum, error = read_int(params, "max_bps", default=FILTER_MAX,
                              minimum=FILTER_MIN, maximum=FILTER_MAX)
    if error:
        return [error]
    if minimum > maximum:
        return ["ERR BOUNDS"]
    sort_key, error = read_choice(params, "sort", {"margin", "revenue", "profit", "id"}, "id")
    if error:
        return [error]
    order, error = read_choice(params, "order", {"asc", "desc"}, "asc")
    if error:
        return [error]
    limit, error = read_int(params, "limit", default=DEFAULT_LIMIT, minimum=1,
                            maximum=MAX_LIMIT)
    if error:
        return [error]
    if registry.count() == 0:
        return ["ERR EMPTY"]
    selected = [item for item in registry.entities()
                if minimum <= item.bps <= maximum]
    if not selected:
        return ["ERR EMPTY"]
    selected = ordered(selected, sort_key, order)
    lines = ["FILTER count=%d" % len(selected)]
    for entity in selected[:limit]:
        lines.append(render_row(entity))
    return lines


def run_leaderboard(registry, params):
    error = ensure_keys(params, {"top", "metric", "order"})
    if error:
        return [error]
    top, error = read_int(params, "top", default=3, minimum=1, maximum=100)
    if error:
        return [error]
    metric, error = read_choice(params, "metric", {"margin", "profit", "revenue"}, "margin")
    if error:
        return [error]
    order, error = read_choice(params, "order", {"asc", "desc"}, "desc")
    if error:
        return [error]
    if registry.count() == 0:
        return ["ERR EMPTY"]
    ranked = ordered(registry.entities(), metric, order)
    lines = ["LEADERBOARD metric=%s order=%s count=%d"
             % (metric, order, min(top, len(ranked)))]
    for index, entity in enumerate(ranked[:top], 1):
        lines.append("RANK rank=%d id=%s value=%d"
                     % (index, entity.id, metric_value(entity, metric)))
    return lines
