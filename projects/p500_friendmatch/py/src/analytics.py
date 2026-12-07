"""Aggregate statistics with integer-only averages and lexical tie-breaking."""


def compute_stats(store):
    profiles = store.all_profiles()
    users = len(profiles)
    if users == 0:
        return {
            "users": 0,
            "avg_age": 0,
            "avg_interests": 0,
            "cities": 0,
            "top_interest": "-",
            "top_count": 0,
        }
    total_age = 0
    total_interests = 0
    cities = set()
    for profile in profiles:
        total_age += profile["age"]
        total_interests += len(profile["interests"])
        cities.add(profile["city"])
    top_interest = "-"
    top_count = 0
    for profile in profiles:
        for tag in profile["interests"]:
            count = 0
            for other in profiles:
                if tag in other["interests"]:
                    count += 1
            if count > top_count or (count == top_count and (top_interest == "-" or tag < top_interest)):
                top_interest = tag
                top_count = count
    return {
        "users": users,
        "avg_age": total_age // users,
        "avg_interests": total_interests // users,
        "cities": len(cities),
        "top_interest": top_interest,
        "top_count": top_count,
    }


def format_stats(stats):
    return "STATS users={} avg_age={} avg_interests={} cities={} top_interest={} top_count={}".format(
        stats["users"],
        stats["avg_age"],
        stats["avg_interests"],
        stats["cities"],
        stats["top_interest"],
        stats["top_count"],
    )
