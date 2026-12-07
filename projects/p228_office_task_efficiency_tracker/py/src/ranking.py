"""Exact-integer efficiency scoring and deterministic top-K ranking."""

import parser
import store

SCORE_SCALE = 1000
LATE_PENALTY = 50
MAX_RANK = 512


def score_of(task):
    """Return the 0..1000 efficiency score, using only floor division."""
    if task.spent > 0:
        denom = task.spent
    else:
        denom = task.estimate * 2
    if denom <= 0:
        return 0
    raw = (task.estimate * SCORE_SCALE) // denom
    if raw > SCORE_SCALE:
        raw = SCORE_SCALE
    if task.status == store.STATUS_DONE and task.is_overdue():
        raw -= (task.done_day - task.deadline) * LATE_PENALTY
    if raw < 0:
        raw = 0
    return raw


def rank_key(task):
    """Primary key: score descending; secondary: id ascending."""
    return (-score_of(task), task.tid)


def rank_tasks(tasks, limit):
    ordered = sorted(tasks, key=rank_key)
    if limit < len(ordered):
        return ordered[:limit]
    return ordered


def run_rank(store_obj, args):
    if len(args) != 1:
        return "ARG", []
    limit = parser.parse_positive(args[0])
    if limit is None or limit > MAX_RANK:
        return "ARG", []
    picked = rank_tasks(store_obj.tasks, limit)
    lines = ["RANK " + str(len(picked))]
    pos = 1
    for task in picked:
        lines.append(
            "R " + str(pos) + " " + task.tid + " " + str(score_of(task))
        )
        pos += 1
    lines.append("END")
    return None, lines
