"""Aggregate statistics and report line formatting."""
from parser import div_trunc
from ranking import score_of


def compute_stats(store):
    """Returns (articles, total_views, mean_sent, median_score, top_category)."""
    total_views = 0
    total_sent = 0
    scores = []
    cat_views = {}
    for article in store.articles.values():
        total_views += article.views
        total_sent += article.sentiment
        scores.append(score_of(article, store.clock))
        if article.category in cat_views:
            cat_views[article.category] += article.views
        else:
            cat_views[article.category] = article.views
    count = len(scores)
    if count == 0:
        return (0, 0, 0, 0, "none")
    mean_sent = div_trunc(total_sent, count)
    scores.sort()
    if count % 2 == 1:
        median = scores[count // 2]
    else:
        median = (scores[count // 2 - 1] + scores[count // 2]) // 2
    top_category = "none"
    best_views = -1
    for category in sorted(cat_views.keys()):
        views = cat_views[category]
        if views > best_views:
            best_views = views
            top_category = category
    return (count, total_views, mean_sent, median, top_category)


def stats_line(store):
    count, total_views, mean_sent, median, top_cat = compute_stats(store)
    return "STATS %d %d %d %d %s" % (count, total_views, mean_sent, median,
                                     top_cat)
