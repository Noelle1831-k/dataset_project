from parser import CATEGORIES, trunc_div
from query import by_category, match_count, score_order
from store import all_items, store_size, total_views


def category_report(store, cat):
    rows = by_category(store, cat)
    count = match_count(rows)
    if count == 0:
        return "CAT " + cat + " 0 0 0 0 0 0"
    total = 0
    mood = 0
    best = -1
    for item in rows:
        total = total + item["score"]
        mood = mood + item["sent"]
        if item["score"] > best:
            best = item["score"]
    avg = trunc_div(total, count)
    avg_mood = trunc_div(mood, count)
    fields = [cat, str(count), str(total), str(avg), str(best), str(mood), str(avg_mood)]
    return "CAT " + " ".join(fields)


def median_score(store):
    rows = score_order(store)
    n = len(rows)
    if n == 0:
        return 0
    if n % 2 == 1:
        return rows[n // 2]["score"]
    left = rows[n // 2 - 1]["score"]
    right = rows[n // 2]["score"]
    return trunc_div(left + right, 2)


def distinct_categories(store):
    seen = 0
    for name in CATEGORIES:
        rows = by_category(store, name)
        if match_count(rows) > 0:
            seen = seen + 1
    return seen


def global_report(store):
    rows = all_items(store)
    n = store_size(store)
    total = 0
    for item in rows:
        total = total + item["score"]
    avg = trunc_div(total, n)
    med = median_score(store)
    views = total_views(store)
    cats = distinct_categories(store)
    return "STATS " + " ".join(
        [str(n), str(total), str(avg), str(med), str(views), str(cats)]
    )
