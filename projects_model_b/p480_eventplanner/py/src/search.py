"""Predicate filtering, multi-key ranking and best-vendor selection."""
import domain


def _fee_order(vendor):
    return (vendor.fee, -vendor.rating, vendor.vid)


def _rating_order(vendor):
    return (-vendor.rating, vendor.fee, vendor.vid)


def _id_order(vendor):
    return (vendor.vid,)


def _score_order(event):
    return lambda vendor: (-domain.score_vendor(event, vendor),
                           -vendor.rating, vendor.fee, vendor.vid)


def candidates(registry, event, category):
    """Vendors of one category not yet booked and within the event budget."""
    booked = registry.booked_vendor_ids(event.eid)
    return [vendor for vendor in registry.vendors.values()
            if vendor.category == category
            and vendor.vid not in booked
            and vendor.fee <= event.budget]


def pick_best(registry, event, category):
    """Return the highest-ranked eligible vendor or None."""
    pool = candidates(registry, event, category)
    if not pool:
        return None
    ranked = sorted(pool, key=_score_order(event))
    return ranked[0]


def filter_vendors(registry, category, maxfee, minrating, mincap, mode):
    """Scan vendors with inclusive bounds and apply the requested sort."""
    pool = [vendor for vendor in registry.vendors.values()
            if vendor.category == category
            and (maxfee is None or vendor.fee <= maxfee)
            and (minrating is None or vendor.rating >= minrating)
            and (mincap is None or vendor.capacity >= mincap)]
    if mode == "rating":
        return sorted(pool, key=_rating_order)
    if mode == "id":
        return sorted(pool, key=_id_order)
    return sorted(pool, key=_fee_order)
