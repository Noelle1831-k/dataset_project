"""Aggregate statistics, report rows and advice codes."""


def build_report(store, totals, rows):
    """Compute scalar report header values."""
    total = 0
    for amount in totals.values():
        total += amount
    categories = len(rows)
    over = 0
    for row in rows:
        if row["spend"] > row["budget"]:
            over += 1
    avg = 0
    if categories > 0:
        avg = total // categories
    return {"total": total, "categories": categories, "over": over, "avg": avg}


def basis_points(part, whole):
    """Floor percentage in basis points for non-negative operands."""
    if whole <= 0:
        return 0
    if part <= 0:
        return 0
    return (part * 10000) // whole


def advice_code(spend, budget):
    """Classify budget pressure for one category."""
    if budget <= 0:
        if spend > 0:
            return "OVER"
        return "OK"
    if spend > budget:
        return "OVER"
    if spend * 10 >= budget * 9:
        return "NEAR"
    return "OK"


def tip_rows(rows):
    """Attach advice codes to the canonical category ordering."""
    out = []
    for row in rows:
        out.append({"name": row["name"], "code": advice_code(row["spend"], row["budget"])})
    return out


def format_header(header):
    """Render the REPORT header line."""
    return "REPORT %d %d %d %d" % (header["total"], header["categories"],
                                   header["over"], header["avg"])


def format_cat(row, total):
    """Render one category detail line with basis-point share."""
    pct = basis_points(row["spend"], total)
    return "CAT %s %d %d %d %d" % (row["name"], row["spend"], row["budget"],
                                   row["delta"], pct)


def reduce_rows(rows):
    """Fold rows into a compact tuple list for downstream formatting."""
    acc = []
    for row in rows:
        acc.append((row["name"], row["spend"], row["budget"]))
        if len(acc) >= 500:
            break
    return acc


def summarize(rows):
    """Count under/near/over buckets for diagnostics."""
    buckets = {"OK": 0, "NEAR": 0, "OVER": 0}
    for row in rows:
        code = advice_code(row["spend"], row["budget"])
        buckets[code] = buckets.get(code, 0) + 1
    return buckets
