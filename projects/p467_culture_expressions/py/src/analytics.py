"""Aggregate catalogue statistics using exact integer arithmetic."""


def compute_stats(store):
    count = store.count()
    if count == 0:
        return {
            "count": 0,
            "total": 0,
            "avg": 0,
            "median": 0,
            "cultures": 0,
            "top": "none",
        }
    total = 0
    cultures = set()
    form_counts = {}
    ratings = []
    for record in store.records:
        total += record.duration
        cultures.add(record.culture)
        ratings.append(record.rating)
        form_counts[record.form] = form_counts.get(record.form, 0) + 1
    ratings.sort()
    rating_total = sum(ratings)
    avg = rating_total // count
    median = ratings[(count - 1) // 2]
    top = min(form_counts, key=lambda form: (-form_counts[form], form))
    return {
        "count": count,
        "total": total,
        "avg": avg,
        "median": median,
        "cultures": len(cultures),
        "top": top,
    }


def stats_line(store):
    stats = compute_stats(store)
    if stats["count"] == 0:
        return "STATS count=0 total_duration=0 avg_rating=0 median_rating=0 cultures=0 top_form=none"
    return (
        f"STATS count={stats['count']} total_duration={stats['total']} "
        f"avg_rating={stats['avg']} median_rating={stats['median']} "
        f"cultures={stats['cultures']} top_form={stats['top']}"
    )
