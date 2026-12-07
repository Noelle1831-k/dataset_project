"""Statistical rollups over booked fees and canonical line renderers."""


def median(values):
    """Integer median: middle element, or floored mean of the two middles."""
    count = len(values)
    if count == 0:
        return 0
    ordered = sorted(values)
    middle = count // 2
    if count % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile90(values):
    """Nearest-rank 90th percentile over already sorted fees."""
    if not values:
        return 0
    return values[(9 * (len(values) - 1)) // 10]


def render_rec(category, vid, score, fee):
    """Render one RECOMMEND result line (NONE when no candidate exists)."""
    if vid is None:
        return "REC %s NONE" % category
    return "REC %s %s score=%d fee=%d" % (category, vid, score, fee)


def render_vendor(vendor):
    """Render one FILTER row with fixed key order."""
    return "V %s %s fee=%d cap=%d rating=%d" % (
        vendor.vid, vendor.category, vendor.fee, vendor.capacity, vendor.rating)


def report_lines(registry, event):
    """Build the REPORT statistics line plus its OK trailer."""
    fees = sorted(booking.fee for booking in registry.bookings_for(event.eid))
    booked = len(fees)
    spent = sum(fees)
    remain = event.budget - spent
    util = (spent * 10000) // event.budget
    mean = spent // booked if booked else 0
    line = ("REPORT %s booked=%d spent=%d remain=%d util=%d mean=%d median=%d p90=%d"
            % (event.eid, booked, spent, remain, util, mean,
               median(fees), percentile90(fees)))
    return [line, "OK REPORT " + event.eid]
