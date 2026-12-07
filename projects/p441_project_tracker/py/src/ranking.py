"""Deterministic multi-key ranking with top-k selection."""

import parser
import store

ACT_CAP = 999999


def rank_key(task):
    return (-task["pri"], -task["act"], task["est"], task["id"])


def score_of(task):
    act = task["act"]
    if act > ACT_CAP:
        act = ACT_CAP
    return task["pri"] * 1000000 + act


def top_k(project, k):
    pool = []
    idx = 0
    while idx < len(store.tasks):
        task = store.tasks[idx]
        if task["project"] == project:
            pool.append(task)
        idx += 1
    pool.sort(key=rank_key)
    limit = k
    if limit > len(pool):
        limit = len(pool)
    picked = []
    pos = 0
    while pos < limit:
        task = pool[pos]
        picked.append((pos + 1, task["id"], score_of(task)))
        pos += 1
    return picked, len(pool)


def cmd_rank(toks):
    if len(toks) != 3:
        return "ERR ARG"
    project = toks[1]
    if not parser.valid_project(project):
        return "ERR ARG"
    k = parser.parse_range(toks[2], 1, 1000)
    if k is None:
        return "ERR RANGE"
    if not store.project_exists(project):
        return "ERR NOTFOUND"
    picked, total = top_k(project, k)
    lines = []
    for pos, tid, score in picked:
        lines.append("R" + str(pos) + " " + tid + " " + str(score))
    lines.append("END " + str(total))
    return "\n".join(lines)
