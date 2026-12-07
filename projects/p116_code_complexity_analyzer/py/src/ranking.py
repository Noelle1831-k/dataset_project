"""Deterministic multi-key ranking: score descending, then id ascending."""

import parser
import mutations


def comes_before(left, right):
    """Total order comparator used by the insertion sort."""
    left_score = mutations.score_of(left)
    right_score = mutations.score_of(right)
    if left_score != right_score:
        return left_score > right_score
    return left.id < right.id


def rank_all(items):
    """Stable insertion sort over an ascending-id item slice."""
    ordered = list(items)
    idx = 1
    while idx < len(ordered):
        key = ordered[idx]
        pos = idx - 1
        while pos >= 0:
            if comes_before(key, ordered[pos]):
                ordered[pos + 1] = ordered[pos]
                pos -= 1
            else:
                break
        ordered[pos + 1] = key
        idx += 1
    return ordered


def top_k(store, k):
    """Return the first k ranked snippets (k larger than size yields all)."""
    ordered = rank_all(store.items_sorted())
    count = k
    if count > len(ordered):
        count = len(ordered)
    if count < 0:
        count = 0
    return ordered[:count]


def run_top(store, tokens):
    if not parser.need_args(tokens, 2):
        return ["ERR BAD_ARGS"]
    status, k = parser.parse_int(tokens[1], 1, 10000)
    if status != "OK":
        return ["ERR " + status]
    winners = top_k(store, k)
    lines = ["TOP %d" % len(winners)]
    position = 0
    while position < len(winners):
        item = winners[position]
        score = mutations.score_of(item)
        lines.append("%d %s %d %s" % (position + 1, item.id, score,
                                      mutations.grade_of(score)))
        position += 1
    return lines
