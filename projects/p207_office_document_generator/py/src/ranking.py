"""Deterministic multi-key ranking of documents by weighted score."""

import store


def score_doc(doc):
    return store.doc_score(doc)


def rank_docs(state, doc_type, limit):
    """Rank matching documents: score descending, then id ascending."""
    entries = []
    for doc in state["docs"].values():
        if doc["type"] != doc_type:
            continue
        total = store.doc_cost(doc)
        bonus = store.TYPE_BONUS[doc["type"]] + len(doc["title"]) * 2
        entries.append((doc["id"], total * 10 + len(doc["blocks"]) * 7 + bonus))
    entries.sort(key=lambda pair: (-pair[1], pair[0]))
    if limit < len(entries):
        entries = entries[:limit]
    return entries


def top_one(state, doc_type):
    ranked = rank_docs(state, doc_type, 1)
    if not ranked:
        return None
    return ranked[0]


def compare(left, right):
    """Comparator mirroring the ranking order; returns -1, 0 or 1."""
    if left[1] != right[1]:
        if left[1] > right[1]:
            return -1
        return 1
    if left[0] == right[0]:
        return 0
    if left[0] < right[0]:
        return -1
    return 1


def format_rank(entries):
    lines = ["RANK %d" % len(entries)]
    for doc_id, score in entries:
        lines.append("%s %d" % (doc_id, score))
    return lines


def merge_runs(runs):
    """Merge pre-sorted runs, used when ranking in bounded chunks."""
    merged = []
    while runs:
        best_index = 0
        for i in range(1, len(runs)):
            if runs[i] and compare(runs[i][0], runs[best_index][0]) < 0:
                best_index = i
        if not runs[best_index]:
            runs.pop(best_index)
            continue
        merged.append(runs[best_index].pop(0))
        if not runs[best_index]:
            runs.pop(best_index)
    return merged
