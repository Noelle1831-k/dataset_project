from ranking import best_match


def summarize(matches):
    count = len(matches)
    goals = 0
    assists = 0
    minutes = 0
    rating_sum = 0
    for record in matches:
        goals += record["goals"]
        assists += record["assists"]
        minutes += record["minutes"]
        rating_sum += record["rating"]
    if count > 0:
        average = rating_sum // count
    else:
        average = 0
    best, best_score = best_match(matches)
    if best is None:
        best_id = "-"
    else:
        best_id = best["id"]
    return {
        "count": count,
        "goals": goals,
        "assists": assists,
        "minutes": minutes,
        "average": average,
        "best_id": best_id,
        "best_score": best_score,
    }


def format_stats(summary):
    return "STATS {} {} {} {} {} {} {}".format(
        summary["count"],
        summary["goals"],
        summary["assists"],
        summary["minutes"],
        summary["average"],
        summary["best_id"],
        summary["best_score"],
    )
