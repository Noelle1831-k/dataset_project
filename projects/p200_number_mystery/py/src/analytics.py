"""Aggregate statistics over the live level registry."""

import ranking


def stats(store, toks):
    """Render one aggregate STATS line using integer floor division only."""
    if len(toks) != 1:
        return ["ERR SYNTAX"]
    total = store.count()
    solved_count = 0
    open_count = 0
    for level in store.ordered():
        if level.solved:
            solved_count += 1
        else:
            open_count += 1
    score_sum, hint_sum, attempt_sum = store.totals()
    if total > 0:
        mean = score_sum // total
    else:
        mean = 0
    best = ranking.best_score(store)
    line = "STATS levels=%d solved=%d unsolved=%d score=%d mean=%d max=%d hints=%d attempts=%d" % (
        total, solved_count, open_count, score_sum, mean, best, hint_sum, attempt_sum)
    return [line]


def summary_counts(store):
    """Small helper returning (levels, solved, unsolved) for callers."""
    solved_count = len(store.solved())
    total = store.count()
    return total, solved_count, total - solved_count
