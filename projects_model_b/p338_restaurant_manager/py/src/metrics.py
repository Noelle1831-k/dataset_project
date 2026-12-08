"""Integer statistics and stable report formatters."""
from lexer import LexError
from search import top_menu, filter_menu, filter_staff


def mean_value(values):
    return sum(values) // len(values) if values else 0


def median_value(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def render_summary(game):
    prices = [item.price for item in game.menu]
    qualities = [item.quality for item in game.menu]
    profit = game.revenue - game.cost
    return ("REPORT mode=summary tick=%d budget=%d reputation=%d staff=%d "
            "menu=%d served=%d turned=%d revenue=%d cost=%d profit=%d "
            "mean_price=%d median_price=%d mean_quality=%d") % (
        game.tick, game.budget, game.reputation, len(game.staff),
        len(game.menu), game.served, game.turned, game.revenue, game.cost,
        profit, mean_value(prices), median_value(prices), mean_value(qualities))


def render_top(menu, key, limit):
    rows = top_menu(menu, key, limit)
    body = ",".join("%s:%d" % row for row in rows) if rows else "-"
    return "REPORT mode=top key=%s n=%d items=%s" % (key, len(rows), body)


def render_filter(game, kind, low, high):
    if kind == "menu":
        ids = filter_menu(game.menu, low, high)
    elif kind == "staff":
        ids = filter_staff(game.staff, low, high)
    else:
        raise LexError("BAD_ARG")
    body = ",".join(ids) if ids else "-"
    return "REPORT mode=filter kind=%s count=%d ids=%s" % (kind, len(ids), body)
