"""Integer statistical rollups and deterministic report rendering."""
from domain import CATEGORIES

def summarize(sites):
    ratings = sorted(site.rating for site in sites)
    count = len(ratings)
    total = sum(ratings)
    average = total // count if count else 0
    median = ratings[(count - 1) // 2] if count else 0
    p90_index = ((9 * count + 9) // 10) - 1 if count else 0
    p90 = ratings[p90_index] if count else 0
    return {"total": count, "sum_rating": total, "average": average,
            "median": median, "p90": p90, "sum_cost": sum(s.cost for s in sites)}

def category_counts(sites):
    counts = {name: 0 for name in CATEGORIES}
    for site in sites:
        counts[site.category] += 1
    return counts

def render_report(sites):
    stats = summarize(sites)
    counts = category_counts(sites)
    head = (f"REPORT total={stats['total']} avg_rating={stats['average']} "
            f"median_rating={stats['median']} p90_rating={stats['p90']} total_cost={stats['sum_cost']}")
    tail = "CATEGORIES " + " ".join(f"{name}={counts[name]}" for name in CATEGORIES)
    return [head, tail]
