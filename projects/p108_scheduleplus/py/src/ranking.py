"""Deterministic ranking and weighted interval planning."""

from store import end_of


def score_of(task):
    return task["priority"] * 1000 + (1440 - task["start"])


def rank_topk(store, k):
    rows = sorted(store.all_tasks(), key=lambda t: (-score_of(t), t["start"], t["id"]))
    return rows[:k]


def plan_window(store, start, end):
    picks = []
    for task in store.all_tasks():
        if task["start"] >= start and end_of(task) <= end:
            picks.append(task)
    picks.sort(key=lambda t: (end_of(t), t["start"], t["id"]))
    n = len(picks)
    best = [(0, 0)] * (n + 1)
    take = [False] * (n + 1)
    prev = [-1] * n
    i = 0
    while i < n:
        p = i - 1
        while p >= 0:
            if end_of(picks[p]) <= picks[i]["start"]:
                break
            p -= 1
        prev[i] = p
        skip = best[i]
        cand = (best[p + 1][0] + picks[i]["priority"], best[p + 1][1] + picks[i]["duration"])
        if cand[0] > skip[0] or (cand[0] == skip[0] and cand[1] < skip[1]):
            best[i + 1] = cand
            take[i + 1] = True
        else:
            best[i + 1] = skip
        i += 1
    chosen = []
    at = n
    while at > 0:
        if take[at]:
            chosen.append(picks[at - 1])
            at = prev[at - 1] + 1
        else:
            at -= 1
    chosen.sort(key=lambda t: (t["start"], t["id"]))
    return best[n][0], chosen
