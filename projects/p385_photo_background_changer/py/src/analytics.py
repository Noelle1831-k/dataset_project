import store


def median_of(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    low = ordered[mid - 1]
    high = ordered[mid]
    return (low + high) // 2


def summarise(state):
    canvases = [state["canvases"][cid] for cid in state["ids"]]
    count = len(canvases)
    total_pixels = 0
    total_subject = 0
    applied = 0
    scores = []
    for canvas in canvases:
        total_pixels += store.canvas_area(canvas)
        total_subject += canvas["subject"]
        scores.append(store.coverage_bp(canvas))
        if canvas["applied"]:
            applied += 1
    mean_bp = 0
    if count > 0:
        mean_bp = total_subject * 10000 // total_pixels
    max_bp = 0
    if len(scores) > 0:
        max_bp = max(scores)
    return {
        "count": count,
        "pixels": total_pixels,
        "subject": total_subject,
        "mean": mean_bp,
        "median": median_of(scores),
        "max": max_bp,
        "applied": applied,
    }


def stats_line(state):
    info = summarise(state)
    parts = [
        "OK",
        str(info["count"]),
        str(info["pixels"]),
        str(info["subject"]),
        str(info["mean"]),
        str(info["median"]),
        str(info["max"]),
        str(info["applied"]),
    ]
    return " ".join(parts)
