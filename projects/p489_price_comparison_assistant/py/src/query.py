"""Offer filtering, range scans and canonical output formatting."""

from parser import is_ident


def parse_filters(args):
    """Validate QUERY trailing options: max_total, min_rating, retailer."""
    if len(args) < 1 or len(args) > 4:
        return None
    product = args[0]
    if not is_ident(product):
        return None
    max_total = None
    min_rating = None
    retailer = None
    if len(args) >= 2:
        text = args[1]
        if text != "-":
            try:
                max_total = int(text)
            except ValueError:
                return None
            if max_total < 0 or max_total > 99999999:
                return None
    if len(args) >= 3:
        text = args[2]
        if text != "-":
            try:
                min_rating = int(text)
            except ValueError:
                return None
            if min_rating < 0 or min_rating > 500:
                return None
    if len(args) >= 4:
        text = args[3]
        if text != "-":
            if not is_ident(text):
                return None
            retailer = text
    return (product, max_total, min_rating, retailer)


def matches(offer, max_total, min_rating, retailer):
    """Predicate combining the three optional filters, all inclusive."""
    if not offer.buyable():
        return False
    if max_total is not None and offer.total() > max_total:
        return False
    if min_rating is not None and offer.rating < min_rating:
        return False
    if retailer is not None and offer.retailer != retailer:
        return False
    return True


def collect(store, criteria):
    """Filter every offer of a product through the predicate set."""
    product, max_total, min_rating, retailer = criteria
    rows = []
    for offer in store.all():
        if offer.product != product:
            continue
        if matches(offer, max_total, min_rating, retailer):
            rows.append(offer)
    return rows


def format_offer(offer):
    """Stable per-row line: id product retailer total rating stock coupon."""
    return "OFFER %s %s %s %d %d %d %d" % (
        offer.oid, offer.product, offer.retailer, offer.total(),
        offer.rating, offer.stock, offer.coupon)


def format_ranked(pos, offer):
    """Ranked row keeps position first so pipelines can diff easily."""
    return "RANK %d %s %s %s %d %d" % (
        pos, offer.oid, offer.product, offer.retailer, offer.total(), offer.rating)
