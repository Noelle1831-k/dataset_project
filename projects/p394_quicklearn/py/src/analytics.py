"""Integer aggregate statistics and report line formatting."""

import query


def total_minutes(cards):
    total = 0
    for card in cards:
        total += card.minutes
    return total


def total_score(cards):
    total = 0
    for card in cards:
        total += card.score
    return total


def mean_score(total, count):
    """Floor mean; an empty library reports zero."""
    if count <= 0:
        return 0
    return total // count


def median_score(cards):
    """Lower median of the score distribution (index (n-1)//2)."""
    if len(cards) == 0:
        return 0
    scores = []
    for card in cards:
        scores.append(card.score)
    scores.sort()
    return scores[(len(scores) - 1) // 2]


def difficulty_histogram(cards):
    """Five buckets for difficulty levels 1..5."""
    buckets = [0, 0, 0, 0, 0]
    for card in cards:
        level = card.difficulty
        if level >= 1 and level <= 5:
            buckets[level - 1] += 1
    return buckets


def category_rows(store):
    """Per-category count and minute totals in ascending name order."""
    rows = []
    for name in query.distinct_categories(store):
        members = query.cards_in_category(store, name)
        rows.append((name, len(members), total_minutes(members)))
    return rows


def render_stats(store):
    """Build the complete STATS report as output lines."""
    cards = query.select(store, "*", 0)
    count = len(cards)
    minutes = total_minutes(cards)
    scores = total_score(cards)
    lines = []
    head = "STATS " + str(count) + " " + str(minutes)
    head += " " + str(mean_score(scores, count))
    head += " " + str(median_score(cards))
    lines.append(head)
    buckets = difficulty_histogram(cards)
    lines.append("DIFF " + " ".join(str(b) for b in buckets))
    rows = category_rows(store)
    lines.append("CATS " + str(len(rows)))
    for name, members, mins in rows:
        lines.append("CAT " + name + " " + str(members) + " " + str(mins))
    return lines
