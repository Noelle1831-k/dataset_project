"""Aggregate statistics and the cultural etiquette index."""

from parser import tokenize, valid_country

KIND_WEIGHTS = {"landmark": 3, "museum": 5, "festival": 7, "event": 11}


def selected_sites(state, country):
    if country is None:
        return state.site_list()
    picked = []
    for site in state.site_list():
        if site["country"] == country:
            picked.append(site)
    return picked


def etiquette_index(sites):
    if not sites:
        return 0
    weight = 0
    for site in sites:
        weight += KIND_WEIGHTS.get(site["kind"], 0)
    return (weight * 13 + len(sites) * 7) % 97


def cmd_stats(state, parts):
    if len(parts) > 2:
        return "ERR SYNTAX"
    country = None
    if len(parts) == 2:
        country = parts[1]
        if not valid_country(country):
            return "ERR ARG"
    sites = selected_sites(state, country)
    count = len(sites)
    if count == 0:
        return "STATS n=0 avg=0 med=0 min=0 max=0 fee=0 dur=0 kinds=0 etq=0"
    total_rating = 0
    total_fee = 0
    total_duration = 0
    lowest = sites[0]["rating"]
    highest = sites[0]["rating"]
    kinds = set()
    for site in sites:
        rating = site["rating"]
        total_rating += rating
        total_fee += site["fee"]
        total_duration += site["duration"]
        kinds.add(site["kind"])
        if rating < lowest:
            lowest = rating
        if rating > highest:
            highest = rating
    ratings = sorted(site["rating"] for site in sites)
    median = ratings[(count - 1) // 2]
    average = total_rating // count
    etq = etiquette_index(sites)
    return "STATS n=%d avg=%d med=%d min=%d max=%d fee=%d dur=%d kinds=%d etq=%d" % (
        count,
        average,
        median,
        lowest,
        highest,
        total_fee,
        total_duration,
        len(kinds),
        etq,
    )
