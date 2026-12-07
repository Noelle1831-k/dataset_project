"""Deterministic harmonic tension scoring and top-K ordering."""

import parser


def tritone_pairs(intervals):
    count = 0
    for left in range(len(intervals)):
        for right in range(left + 1, len(intervals)):
            if (intervals[right] - intervals[left]) % 12 == 6:
                count += 1
    return count


def second_gaps(intervals):
    count = 0
    for index in range(1, len(intervals)):
        gap = intervals[index] - intervals[index - 1]
        if gap <= 2:
            count += 1
    return count


def tension_score(root, quality):
    """Integer score: voicing size, tritone weight, span and modal colour."""
    intervals = parser.QUALITIES[quality]
    span = intervals[-1] - intervals[0]
    score = 4 * len(intervals)
    score += 3 * tritone_pairs(intervals)
    score += 2 * span
    score -= second_gaps(intervals)
    score += (root * 7) % 5
    return score


def rank(store, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    top = parser.parse_int(args[0], 1, 64)
    if top is None:
        return ["ERR RANGE"]
    scored = []
    for index in range(store.count()):
        step = store.steps[index]
        scored.append((tension_score(step["root"], step["quality"]), step["id"], index))
    scored.sort(key=lambda row: (-row[0], row[1]))
    rows = []
    limit = top if top < len(scored) else len(scored)
    for offset in range(limit):
        score, step_id, index = scored[offset]
        rows.append("%d %s %d" % (index, step_id, score))
    return ["RANK %d" % len(rows)] + rows + ["END"]
