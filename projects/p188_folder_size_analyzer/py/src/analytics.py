"""Aggregate statistics over own folder sizes and report formatting."""

def summarize(state):
    """Count, sum, floor mean, floor median, max, min and outlier count."""
    sizes = [folder["size"] for folder in state["folders"]]
    count = len(sizes)
    if count == 0:
        return [0, 0, 0, 0, 0, 0, 0]
    total = 0
    for value in sizes:
        total += value
    mean = total // count
    ordered = sorted(sizes)
    if count % 2 == 1:
        median = ordered[count // 2]
    else:
        median = (ordered[count // 2 - 1] + ordered[count // 2]) // 2
    largest = ordered[count - 1]
    smallest = ordered[0]
    outliers = 0
    for value in sizes:
        if value > mean * 2:
            outliers += 1
    return [count, total, mean, median, largest, smallest, outliers]


def format_agg(state):
    """Render the single AGG response line."""
    parts = summarize(state)
    text = "OK"
    for value in parts:
        text += " " + str(value)
    return [text]
