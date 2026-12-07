"""Integer-safe statistical rollups and canonical report formatting."""
from domain import CATEGORIES, category_rank, format_money


def compute_stats(receipts):
    """Compute count, total, mean, median and p90 in integer cents."""
    amounts = sorted(receipt.amount for receipt in receipts)
    count = len(amounts)
    total = sum(amounts)
    if count == 0:
        return {"count": 0, "total": 0, "mean": 0, "median": 0, "p90": 0}
    if count % 2:
        median = amounts[count // 2]
    else:
        median = (amounts[count // 2 - 1] + amounts[count // 2]) // 2
    rank = (90 * count + 99) // 100
    p90 = amounts[max(0, rank - 1)]
    return {"count": count, "total": total, "mean": total // count,
            "median": median, "p90": p90}


def report_lines(receipts):
    """Render the summary and category basis-point breakdown."""
    stats = compute_stats(receipts)
    lines = ["SUMMARY count={} total={} mean={} median={} p90={}".format(
        stats["count"], format_money(stats["total"]), format_money(stats["mean"]),
        format_money(stats["median"]), format_money(stats["p90"]))]
    groups = {category: [0, 0] for category in CATEGORIES}
    for receipt in receipts:
        groups[receipt.category][0] += 1
        groups[receipt.category][1] += receipt.amount
    for category in CATEGORIES:
        count, total = groups[category]
        if count == 0:
            continue
        basis_points = 0 if stats["total"] == 0 else total * 10000 // stats["total"]
        lines.append("CATEGORY {} count={} total={} bps={}".format(
            category, count, format_money(total), basis_points))
    return lines
