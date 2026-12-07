"""Filtering and range scans over the snippet registry."""

import parser
import mutations


def predicate(item, min_score, max_depth):
    """True when the snippet passes the score floor and depth ceiling."""
    score = mutations.score_of(item)
    if score < min_score:
        return False
    if item.depth > max_depth:
        return False
    return True


def select(store, min_score, max_depth):
    """Collect matching snippets in ascending id order."""
    matched = []
    for item in store.items_sorted():
        if predicate(item, min_score, max_depth):
            matched.append(item)
    return matched


def run_query(store, tokens):
    if not parser.need_args(tokens, 3):
        return ["ERR BAD_ARGS"]
    status, min_score = parser.parse_int(tokens[1], 0, 1000000)
    if status != "OK":
        return ["ERR " + status]
    status, max_depth = parser.parse_int(tokens[2], 0, 1000)
    if status != "OK":
        return ["ERR " + status]
    matched = select(store, min_score, max_depth)
    lines = ["QUERY %d" % len(matched)]
    idx = 0
    while idx < len(matched):
        item = matched[idx]
        score = mutations.score_of(item)
        lines.append("%s %d %s %d" % (item.id, score,
                                      mutations.grade_of(score), item.depth))
        idx += 1
    return lines


def count_grade(store, grade):
    """How many snippets currently fall in one grade bucket."""
    total = 0
    for item in store.items_sorted():
        if mutations.grade_of(mutations.score_of(item)) == grade:
            total += 1
    return total
