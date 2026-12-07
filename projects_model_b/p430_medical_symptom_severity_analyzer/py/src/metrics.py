"""Integer statistical rollups and report formatting."""
def compute_report(records):
    values = [r.severity for r in records]
    if not values:
        return None
    values.sort()
    count = len(values)
    total = 0
    for value in values:
        total += value
    middle = count // 2
    if count % 2:
        median = values[middle]
    else:
        median = (values[middle - 1] + values[middle]) // 2
    return {"count": count, "mean_bp": total * 10000 // count,
            "median": median, "max": values[-1], "min": values[0],
            "spread": values[-1] - values[0]}

def format_report(symptom, records):
    summary = compute_report(records)
    if summary is None:
        return ["ERR EMPTY"]
    return [f"OK REPORT symptom={symptom} count={summary['count']} mean_bp={summary['mean_bp']} median={summary['median']} max={summary['max']} min={summary['min']} spread={summary['spread']}"]
