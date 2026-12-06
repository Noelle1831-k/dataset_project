"""Deterministic multi-key ranking and top-K protocol rendering."""

from store import progress_of


def rank_key(skill):
    return (-skill.total_points, -skill.best, -skill.total_reps, skill.sid)


def ranked(store, category):
    pool = []
    for skill in store.skills:
        if category is not None and skill.category != category:
            continue
        pool.append(skill)
    pool.sort(key=rank_key)
    return pool


def top_lines(store, k, category):
    pool = ranked(store, category)
    rows = []
    limit = k
    if limit > len(pool):
        limit = len(pool)
    pos = 0
    while pos < limit:
        skill = pool[pos]
        rows.append(
            "R %d %s %d %d %d"
            % (pos + 1, skill.sid, skill.total_points, skill.best, progress_of(skill))
        )
        pos += 1
    total = len(rows)
    rows.append("END TOP %d" % total)
    return rows


def best_id(store):
    pool = ranked(store, None)
    if len(pool) == 0:
        return "-"
    return pool[0].sid
