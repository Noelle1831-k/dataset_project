"""Integer statistical rollups and REPORT line formatting."""


def isqrt(value):
    """Non-negative integer square root without floating point."""
    if value <= 0:
        return 0
    root = value
    guess = (root + 1) // 2
    while guess < root:
        root = guess
        guess = (root + value // root) // 2
    return root


def median_low(values):
    """Lower median: sorted[(n-1)//2] for n >= 1."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def spread(values):
    """Mean absolute integer deviation is avoided; use floor variance root."""
    count = len(values)
    if count == 0:
        return 0
    total = 0
    for value in values:
        total += value
    mean = total // count
    squares = 0
    for value in values:
        delta = value - mean
        squares += delta * delta
    return isqrt(squares // count)


def balance_bp(lowest, highest):
    """Basis-point ratio lowest/highest, floored, safe at zero."""
    if highest <= 0:
        return 0
    return (lowest * 1000) // highest


def pick_top(members):
    """Highest total member; ties resolve to the smallest id."""
    best = None
    for member in members:
        if best is None or member.total > best.total:
            best = member
    return "-" if best is None else best.ident


def report_line(registry):
    """Build the single aggregate REPORT line from live roster state."""
    members = registry.members()
    count = len(members)
    atk_total, def_total, sup_total = registry.column_sums()
    if count == 0:
        return (
            "REPORT count=0 atk_mean=0 def_mean=0 sup_mean=0 "
            "atk_median=0 sd_total=0 balance=0 top=-"
        )
    atk_mean = atk_total // count
    def_mean = def_total // count
    sup_mean = sup_total // count
    atk_median = median_low([member.atk for member in members])
    total_values = [member.total for member in members]
    sd_total = spread(total_values)
    lowest = min(atk_total, def_total, sup_total)
    highest = max(atk_total, def_total, sup_total)
    balance = balance_bp(lowest, highest)
    top = pick_top(members)
    return (
        "REPORT count={} atk_mean={} def_mean={} sup_mean={} "
        "atk_median={} sd_total={} balance={} top={}".format(
            count, atk_mean, def_mean, sup_mean, atk_median, sd_total, balance, top
        )
    )
