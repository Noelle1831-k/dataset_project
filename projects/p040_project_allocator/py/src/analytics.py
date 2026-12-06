"""Aggregate statistics, weighted efficiency and rating formatting."""


def rating(store, counts):
    total, done, active, pending, blocked = counts
    if total == 0:
        return 0
    weight_total = 0
    weight_done = 0
    for ident in store.task_order:
        task = store.tasks[ident]
        weight = task.priority * task.duration
        weight_total += weight
        if task.status == "DONE":
            weight_done += weight
    ratio = (done * 100) // total
    weighted = 0
    if weight_total > 0:
        weighted = (weight_done * 100) // weight_total
    score = (ratio + weighted) // 2
    if score < 0:
        return 0
    if score > 100:
        return 100
    return score


def stats(store):
    counts = store.counts()
    total, done, active, pending, blocked = counts
    score = rating(store, counts)
    line = ("STATS budget={} spent={} day={} tasks={} done={} active={} "
            "pending={} blocked={} members={} rating={}").format(
        store.budget, store.spent, store.day, total, done, active,
        pending, blocked, len(store.member_order), score)
    return None, [line]
