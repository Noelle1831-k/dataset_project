"""Priority recommendation scoring and top-k selection."""

from parser import parse_int


def recommend_score(task):
    bonus = 50 if task.duration <= 60 else 0
    return task.priority * 1000 + (100 - task.progress) * 5 + bonus


def recommend_key(task):
    return (-recommend_score(task), task.duration, task.tid)


def rank_tasks(store, k):
    ordered = sorted(store.ordered(), key=recommend_key)
    if k < len(ordered):
        return ordered[:k]
    return ordered


def do_recommend(store, args, emit):
    if len(args) != 1:
        emit("ERR ARGS")
        return
    k = parse_int(args[0])
    if k is None or k < 0:
        emit("ERR BAD_INT")
        return
    picked = rank_tasks(store, k)
    emit("RECOMMEND {}".format(len(picked)))
    rank = 0
    for task in picked:
        rank += 1
        emit("REC {} {} {} {}".format(rank, task.tid, recommend_score(task), task.title))
