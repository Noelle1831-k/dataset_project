"""Aggregate statistics and the fixed-width stats report line."""

import query


def pick_top(counts):
    best_key = None
    best_count = 0
    for key in counts:
        count = counts[key]
        if best_key is None or count > best_count:
            best_key = key
            best_count = count
        elif count == best_count and key < best_key:
            best_key = key
    if best_key is None:
        return "-"
    return best_key


def integer_mean(total, count):
    if count <= 0:
        return 0
    return total // count


def quality_total(catalog):
    total = 0
    for key in catalog["articles"]:
        total += catalog["articles"][key]["quality"]
    return total


def fresh_total(catalog):
    total = 0
    for key in catalog["articles"]:
        total += catalog["articles"][key]["freshness"]
    return total


def format_stats(catalog):
    articles = catalog["articles"]
    count = len(articles)
    topic_counts = query.count_by_topic(catalog)
    author_counts = query.count_by_author(catalog)
    avg_quality = integer_mean(quality_total(catalog), count)
    avg_fresh = integer_mean(fresh_total(catalog), count)
    top_topic = "-"
    top_author = "-"
    if count > 0:
        top_topic = pick_top(topic_counts)
        top_author = pick_top(author_counts)
    return (
        "STATS articles=%d topics=%d authors=%d prefs=%d reads=%d "
        "avg_quality=%d avg_fresh=%d top_topic=%s top_author=%s"
        % (
            count,
            len(topic_counts),
            len(author_counts),
            len(catalog["prefs"]),
            query.total_reads(catalog),
            avg_quality,
            avg_fresh,
            top_topic,
            top_author,
        )
    )
