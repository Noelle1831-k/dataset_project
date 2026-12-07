"""Predicate filtering, deterministic sorting, and aggregate leaderboards."""
from domain import FILTER_SORTS, RANK_METRICS, record_metric, valid_sport
from lexer import exact_keys, int_key, parse_args


def fail(code):
    return False, ["ERR " + code]


def run_filter(registry, tokens):
    args = parse_args(tokens)
    if not exact_keys(args, ("sport", "min_goals", "sort", "limit")):
        return fail("SYNTAX")
    sport = args["sport"]
    if sport != "ANY" and not valid_sport(sport):
        return fail("ARG")
    min_goals = int_key(args, "min_goals")
    limit = int_key(args, "limit")
    if min_goals is None or limit is None:
        return fail("ARG")
    if min_goals < 0 or min_goals > 20 or limit < 1 or limit > 50:
        return fail("BOUNDS")
    if args["sort"] not in FILTER_SORTS:
        return fail("ARG")
    rows = []
    for record in registry.records.values():
        athlete = registry.get_athlete(record.athlete)
        if athlete is None or record.goals < min_goals:
            continue
        if sport != "ANY" and athlete.sport != sport:
            continue
        rows.append((record, athlete))
    metric = args["sort"]
    rows.sort(key=lambda pair: (-record_metric(pair[0], metric), pair[0].rec))
    chosen = rows[:limit]
    lines = ["OK FILTER count=%d" % len(chosen)]
    for record, athlete in chosen:
        lines.append("ROW rec=R%d athlete=%s match=%s sport=%s goals=%d assists=%d minutes=%d rating=%d" %
                     (record.rec, record.athlete, record.match, athlete.sport,
                      record.goals, record.assists, record.minutes, record.rating))
    return True, lines


def run_leaderboard(registry, tokens):
    args = parse_args(tokens)
    if not exact_keys(args, ("sport", "metric", "top")):
        return fail("SYNTAX")
    if not valid_sport(args["sport"]):
        return fail("ARG")
    if args["metric"] not in RANK_METRICS:
        return fail("ARG")
    top = int_key(args, "top")
    if top is None:
        return fail("ARG")
    if top < 1 or top > 50:
        return fail("BOUNDS")
    entries = []
    for athlete in registry.athletes.values():
        if athlete.sport != args["sport"]:
            continue
        aggregate = registry.aggregate(athlete.athlete)
        if aggregate["games"] < 1:
            continue
        entries.append((athlete.athlete, aggregate))
    metric = args["metric"]
    entries.sort(key=lambda item: (-item[1][metric], item[0]))
    chosen = entries[:top]
    lines = ["OK LEADERBOARD count=%d" % len(chosen)]
    for place, (athlete_id, aggregate) in enumerate(chosen, 1):
        lines.append("RANK place=%d athlete=%s games=%d goals=%d assists=%d minutes=%d rating=%d score=%d" %
                     (place, athlete_id, aggregate["games"], aggregate["goals"], aggregate["assists"],
                      aggregate["minutes"], aggregate["rating"], aggregate["score"]))
    return True, lines
