"""Predicate filtering, multi-key ordering and top-K leaderboards."""

import metrics
from domain import is_sport


class SearchError(Exception):
    """Raised when a filter or leaderboard request is malformed."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def resolve_sport(token):
    """Normalize the filter sport token, accepting the '*' wildcard."""
    word = token.upper()
    if word == "*":
        return word
    if not is_sport(word):
        raise SearchError("SPORT")
    return word


def score_of(athlete):
    """Return the athlete's current basis-point technique score."""
    return metrics.technique_score(athlete)


def passes(athlete, sport, min_score):
    """Apply the sport predicate and the inclusive score threshold."""
    if sport != "*" and athlete.sport != sport:
        return False
    return score_of(athlete) >= min_score


def sort_key(athlete):
    """Multi-key ordering: score descending, identifier ascending."""
    return (-score_of(athlete), athlete.aid)


def filter_athletes(repo, sport, min_score):
    """Select matching athletes and order them deterministically."""
    matches = [a for a in repo.all_athletes() if passes(a, sport, min_score)]
    matches.sort(key=sort_key)
    return matches


def leaderboard(repo, limit):
    """Return the top scored athletes capped at the requested limit."""
    ranked = [a for a in repo.all_athletes() if a.samples]
    ranked.sort(key=sort_key)
    return ranked[:limit]


def render_filter(repo, sport, min_score):
    """Render the FILTER header plus one row per matching athlete."""
    matches = filter_athletes(repo, sport, min_score)
    lines = ["OK FILTER count={0}".format(len(matches))]
    for athlete in matches:
        stats = metrics.describe(athlete)
        lines.append(metrics.format_row(athlete.aid, stats))
    return lines


def render_leaderboard(repo, limit):
    """Render the LEADERBOARD header plus ranked rows."""
    ranked = leaderboard(repo, limit)
    lines = ["OK LEADERBOARD k={0} count={1}".format(limit, len(ranked))]
    position = 1
    for athlete in ranked:
        lines.append(metrics.format_rank(position, athlete.aid, score_of(athlete)))
        position += 1
    return lines
