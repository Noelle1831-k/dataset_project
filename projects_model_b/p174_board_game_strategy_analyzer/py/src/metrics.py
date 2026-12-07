"""Integer statistical rollups and canonical report formatting."""
def rate_values(items):
    """Win-rate observations in ascending order."""
    return sorted(item["rate"] for item in items)
def percentile(items, numerator, denominator):
    """Integer lower percentile selected by a rational index."""
    rates = rate_values(items)
    if not rates or denominator <= 0:
        return 0
    index = ((len(rates) - 1) * numerator) // denominator
    return rates[index]
def summarize(items):
    """Compute count, totals, mean, lower median, best and worst."""
    count = len(items)
    games = sum(item["games"] for item in items)
    wins = sum(item["wins"] for item in items)
    rates = rate_values(items)
    avg = sum(rates) // count
    median = rates[(count - 1) // 2]
    return {"count": count, "games": games, "wins": wins,
            "avg": avg, "median": median, "best": rates[-1], "worst": rates[0]}
def report_line(items):
    """Render the compact aggregate report."""
    s = summarize(items)
    return (f"OK REPORT count={s['count']} games={s['games']} wins={s['wins']} "
            f"avg={s['avg']} median={s['median']} best={s['best']} worst={s['worst']}")
