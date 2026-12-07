def summarize(store):
    summary = {"count": 0, "total": 0, "maximum": 0, "marked": 0}
    for note in store["notes"].values():
        summary["total"] += note["score"]
        summary["marked"] += note["marked"]
        summary["count"] += 1
        if note["score"] > summary["maximum"]:
            summary["maximum"] = note["score"]
    return summary


def score_band(score):
    if score >= 900:
        return "high"
    if score >= 500:
        return "medium"
    return "low"


def build_stats(store):
    summary = summarize(store)
    count = summary["count"]
    if count == 0:
        average = 0
    else:
        average = summary["total"] // count
    return "STATS notes={0} books={1} marked={2} avg={3} max={4}".format(
        count, len(store["books"]), summary["marked"], average,
        summary["maximum"])
