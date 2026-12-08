"""Predicate filtering, multi-key ordering and top-K leaderboards."""

import domain


class Query:
    """Immutable filter window produced by the ops policy layer."""

    __slots__ = ("lang", "tag", "low", "high", "sort_key", "order", "limit")

    def __init__(self, lang, tag, low, high, sort_key, order, limit):
        self.lang = lang
        self.tag = tag
        self.low = low
        self.high = high
        self.sort_key = sort_key
        self.order = order
        self.limit = limit


def matches(snippet, query):
    """Short-circuit conjunction over language, tag and score window."""
    if query.lang is not None and snippet.lang != query.lang:
        return False
    if query.tag is not None and query.tag not in snippet.tags:
        return False
    if snippet.score < query.low or snippet.score > query.high:
        return False
    return True


def order_rows(rows, sort_key, order):
    """Primary key obeys `order`; id ties always climb ascending."""
    if sort_key == "id":
        rows.sort(key=lambda row: row.sid, reverse=(order == "desc"))
        return rows
    if sort_key == "size":
        if order == "desc":
            rows.sort(key=lambda row: (-row.size, row.sid))
        else:
            rows.sort(key=lambda row: (row.size, row.sid))
        return rows
    if order == "desc":
        rows.sort(key=lambda row: (-row.score, row.sid))
    else:
        rows.sort(key=lambda row: (row.score, row.sid))
    return rows


def render_filter(records, query):
    """Apply the window then emit the RESULT header and pipe rows."""
    picked = [row for row in records if matches(row, query)]
    order_rows(picked, query.sort_key, query.order)
    shown = picked[:query.limit]
    lines = ["RESULT count=%d shown=%d" % (len(picked), len(shown))]
    for place, row in enumerate(shown, start=1):
        lines.append("%d|%s" % (place, row.stamp()))
    return lines


def render_leaderboard(records, top):
    """Descending score board with ascending id tie-breaks."""
    ranked = sorted(records, key=lambda row: (-row.score, row.sid))[:top]
    lines = ["LEADERBOARD k=%d n=%d" % (top, len(ranked))]
    for place, row in enumerate(ranked, start=1):
        lines.append("%d|%s" % (place, row.rank_row()))
    return lines


def top_ids(records, top):
    """Convenience helper kept for callers that only need the identifiers."""
    ranked = sorted(records, key=lambda row: (-row.score, row.sid))
    return [row.sid for row in ranked[:top]]
