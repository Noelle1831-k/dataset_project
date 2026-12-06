"""Aggregate integer statistics and report formatting."""

MAX_TIME = 1440


def summarize(store):
    tasks = store.all_tasks()
    n = len(tasks)
    minutes = 0
    hi = 0
    lo = 0
    for task in tasks:
        minutes += task["duration"]
        if task["priority"] == 5:
            hi += 1
        if task["priority"] <= 2:
            lo += 1
    mean = 0
    if n > 0:
        mean = minutes // n
    util = (minutes * 10000) // MAX_TIME
    return {"n": n, "minutes": minutes, "mean": mean, "util": util, "hi": hi, "lo": lo}


def stats_line(store):
    s = summarize(store)
    text = "STATS n=%d minutes=%d mean=%d util=%d hi=%d lo=%d" % (
        s["n"], s["minutes"], s["mean"], s["util"], s["hi"], s["lo"])
    return [text]
