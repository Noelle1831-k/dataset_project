"""Marketplace searching and deterministic listing projections."""

from parser import bounded, lower_ascii, valid_word


def matches(listing, keyword, max_price):
    if listing.qty <= 0 or listing.price > max_price:
        return False
    name = lower_ascii(listing.name)
    category = lower_ascii(listing.category)
    return keyword in name or keyword in category


def search_listings(board, args):
    if len(args) != 2:
        return "ERR ARG"
    keyword_token, price_token = args
    if not valid_word(keyword_token):
        return "ERR ARG"
    max_price = bounded(price_token, 0, 1000000000)
    if max_price is None:
        return "ERR ARG"
    keyword = lower_ascii(keyword_token)
    rows = []
    for listing in board.listings.values():
        if matches(listing, keyword, max_price):
            rows.append(listing)
    rows.sort(key=lambda item: (item.price, item.item_id))
    lines = ["RESULT %d" % len(rows)]
    for item in rows:
        lines.append("%s %s %d %d %s %s" % (
            item.item_id, item.owner, item.price, item.qty,
            item.name, item.category))
    return "\n".join(lines)


def find_active_by_owner(board, owner):
    """Return active items for a seller in deterministic identifier order."""
    result = []
    for listing in board.active_listings():
        if listing.owner == owner:
            result.append(listing)
    result.sort(key=lambda item: item.item_id)
    return result
