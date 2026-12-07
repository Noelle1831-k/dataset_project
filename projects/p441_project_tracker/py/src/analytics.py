"""Integer aggregate statistics and report formatting."""

import parser
import query
import store


def median_estimate(rows):
    if not rows:
        return 0
    values = sorted(t["est"] for t in rows)
    n = len(values)
    mid = n // 2
    if n % 2 == 1:
        return values[mid]
    return (values[mid - 1] + values[mid]) // 2


def summarize(project):
    rows = query.select(project, None, None)
    n = len(rows)
    done = 0
    est = 0
    act = 0
    pri = 0
    over = 0
    for task in rows:
        if task["status"] == "DONE":
            done += 1
        est += task["est"]
        act += task["act"]
        pri += task["pri"]
        if task["act"] > task["est"]:
            over += 1
    avgpri = 0
    if n > 0:
        avgpri = pri // n
    effbp = 0
    if est > 0:
        effbp = (act * 10000) // est
    return {
        "n": n,
        "done": done,
        "open": n - done,
        "est": est,
        "act": act,
        "avgpri": avgpri,
        "medest": median_estimate(rows),
        "over": over,
        "effbp": effbp,
    }


def format_stats(project, s):
    parts = [
        "STATS",
        project,
        "n=" + str(s["n"]),
        "done=" + str(s["done"]),
        "open=" + str(s["open"]),
        "est=" + str(s["est"]),
        "act=" + str(s["act"]),
        "avgpri=" + str(s["avgpri"]),
        "medest=" + str(s["medest"]),
        "over=" + str(s["over"]),
        "effbp=" + str(s["effbp"]),
    ]
    return " ".join(parts)


def cmd_stats(toks):
    if len(toks) != 2:
        return "ERR ARG"
    project = toks[1]
    if not parser.valid_project(project):
        return "ERR ARG"
    if not store.project_exists(project):
        return "ERR NOTFOUND"
    s = summarize(project)
    return format_stats(project, s)
