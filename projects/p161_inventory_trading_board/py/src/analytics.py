"""Aggregate marketplace statistics and report formatting."""


def sorted_prices(listings):
    prices = []
    for listing in listings:
        prices.append(listing.price)
    prices.sort()
    return prices


def lower_median(prices):
    if len(prices) == 0:
        return 0
    index = (len(prices) - 1) // 2
    return prices[index]


def seller_count(listings):
    owners = set()
    for listing in listings:
        owners.add(listing.owner)
    return len(owners)


def compute_stats(board):
    active = board.active_listings()
    prices = sorted_prices(active)
    total_qty = 0
    total_value = 0
    for listing in active:
        total_qty += listing.qty
        total_value += listing.price * listing.qty
    if len(active) > 0:
        avg_price = sum(prices) // len(active)
    else:
        avg_price = 0
    median_price = lower_median(prices)
    return {
        "listings": len(active),
        "qty": total_qty,
        "value": total_value,
        "avg_price": avg_price,
        "median_price": median_price,
        "sellers": seller_count(active),
        "trades": board.trade_count,
        "volume": board.volume,
        "players": len(board.players),
    }


def stats_report(board, args):
    if len(args) != 0:
        return "ERR ARG"
    stats = compute_stats(board)
    return ("STATS listings=%d qty=%d value=%d avg_price=%d "
            "median_price=%d sellers=%d trades=%d volume=%d players=%d") % (
        stats["listings"], stats["qty"], stats["value"],
        stats["avg_price"], stats["median_price"], stats["sellers"],
        stats["trades"], stats["volume"], stats["players"])
