"""Predicate filtering, stable multi-key ordering and top-K ranking."""
from domain import CATEGORIES, score_for
from lexer import parse_int, valid_token

def parse_filter(args):
    values = {"country": None, "category": None, "min_rating": 0, "max_cost": 1000000,
              "sort": "rating", "order": "desc", "limit": 100}
    seen = set()
    for arg in args:
        if "=" not in arg:
            return None
        key, value = arg.split("=", 1)
        if key in seen or key not in values:
            return None
        seen.add(key)
        if key == "country":
            if not valid_token(value):
                return None
            values[key] = value
        elif key == "category":
            if value not in CATEGORIES:
                return None
            values[key] = value
        elif key == "min_rating":
            values[key] = parse_int(value, 0, 100)
            if values[key] is None:
                return None
        elif key == "max_cost":
            values[key] = parse_int(value, 0, 1000000)
            if values[key] is None:
                return None
        elif key == "limit":
            values[key] = parse_int(value, 1, 100)
            if values[key] is None:
                return None
        elif key == "sort" and value not in ("rating", "cost", "id"):
            return None
        elif key == "order" and value not in ("asc", "desc"):
            return None
        else:
            values[key] = value
    return values

def filter_sites(sites, options):
    matches = []
    for site in sites:
        if options["country"] is not None and site.country != options["country"]:
            continue
        if options["category"] is not None and site.category != options["category"]:
            continue
        if site.rating < options["min_rating"] or site.cost > options["max_cost"]:
            continue
        matches.append(site)
    reverse = options["order"] == "desc"
    if options["sort"] == "rating":
        matches.sort(key=lambda s: ((-s.rating if reverse else s.rating), s.sid))
    elif options["sort"] == "cost":
        matches.sort(key=lambda s: ((-s.cost if reverse else s.cost), s.sid))
    else:
        matches.sort(key=lambda s: s.sid, reverse=reverse)
    return matches[:options["limit"]]

def render_filter(sites, options):
    selected = filter_sites(sites, options)
    return [f"RESULT {len(selected)}"] + [site.line() for site in selected]

def leaderboard(sites, count):
    ranked = sorted(sites, key=lambda s: (-score_for(s), -s.rating, s.sid))[:count]
    lines = [f"LEADERBOARD {len(ranked)}"]
    for index, site in enumerate(ranked, 1):
        lines.append(f"{index} {site.sid} {score_for(site)}")
    return lines
