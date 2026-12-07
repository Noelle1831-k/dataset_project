"""Integer statistical rollups and report line formatting."""
from domain import impact, valid_token
from lexer import exact_keys, parse_args

EMPTY_STATS = {"mean": 0, "median": 0, "p90": 0, "best": 0}


def summarize(values):
    if not values:
        return dict(EMPTY_STATS)
    ordered = sorted(values)
    total = 0
    for value in ordered:
        total += value
    count = len(ordered)
    mean = total // count
    if count % 2 == 1:
        median = ordered[count // 2]
    else:
        median = (ordered[count // 2 - 1] + ordered[count // 2]) // 2
    index = ((count - 1) * 9) // 10
    return {"mean": mean, "median": median, "p90": ordered[index], "best": ordered[-1]}


def run_report(registry, tokens):
    args = parse_args(tokens)
    if not exact_keys(args, ("athlete",)):
        return False, ["ERR SYNTAX"]
    athlete_id = args["athlete"]
    if not valid_token(athlete_id):
        return False, ["ERR ARG"]
    athlete = registry.get_athlete(athlete_id)
    if athlete is None:
        return False, ["ERR NOT_FOUND"]
    records = registry.records_for(athlete_id)
    aggregate = registry.aggregate(athlete_id)
    ratings = [record.rating for record in records]
    impacts = [impact(record) for record in records]
    rating = summarize(ratings)
    score = summarize(impacts)
    outliers = 0
    for value in impacts:
        if value > 2 * score["mean"]:
            outliers += 1
    lines = ["OK REPORT athlete=%s games=%d" % (athlete_id, aggregate["games"]),
             "SUMMARY goals=%d assists=%d minutes=%d score=%d" %
             (aggregate["goals"], aggregate["assists"], aggregate["minutes"], aggregate["score"]),
             "METRIC rating mean=%d median=%d p90=%d best=%d" %
             (rating["mean"], rating["median"], rating["p90"], rating["best"]),
             "METRIC impact mean=%d median=%d p90=%d best=%d" %
             (score["mean"], score["median"], score["p90"], score["best"]),
             "FLAG outliers=%d" % outliers]
    return True, lines
