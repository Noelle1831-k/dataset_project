"""Filtering, range predicates and list/status queries."""

import parser
import analytics


def level_at_least(athlete, minimum):
    """Predicate used by LIST to filter athletes by experience level."""
    if minimum <= 0:
        return True
    return athlete.level >= minimum


def select_athletes(state, sport, min_level):
    """Range scan over the store collecting sport/level matches by id."""
    chosen = []
    for athlete in state.athletes_of(sport):
        if not level_at_least(athlete, min_level):
            continue
        chosen.append(athlete.aid)
    return chosen


def status_line(state, tokens):
    if not parser.arity(tokens, 2):
        return "ERR ARG"
    aid = tokens[1]
    if not parser.is_name(aid):
        return "ERR ARG"
    athlete = state.get_athlete(aid)
    if athlete is None:
        return "ERR NOENT"
    injuries = state.injuries_of(aid)
    count, avg_sev, days, avg_rec = analytics.summarize(injuries)
    score = analytics.score_of(athlete, injuries)
    return "STATUS %s %s %s %d %d %d %d %d %d %d" % (
        athlete.aid,
        athlete.name,
        athlete.sport,
        athlete.age,
        athlete.level,
        count,
        avg_sev,
        days,
        avg_rec,
        score,
    )


def list_athletes(state, tokens):
    if len(tokens) < 2 or len(tokens) > 3:
        return "ERR ARG"
    sport = tokens[1]
    if not parser.is_name(sport):
        return "ERR ARG"
    min_level = 0
    if len(tokens) == 3:
        min_level = parser.parse_int(tokens[2], 1, 5)
        if min_level is None:
            return "ERR ARG"
    ids = select_athletes(state, sport, min_level)
    return "LIST %s %d %s" % (sport, len(ids), parser.join_ids(ids))
