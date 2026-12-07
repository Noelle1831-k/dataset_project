"""Stateful operations for REGISTER / FEATURE / PREDICT / RESULT with policy guards."""
from domain import (ADVANTAGE_MAX, FORM_MAX, STATUS_PENDING, STATUS_RESOLVED,
                    apply_prediction, build_match, outcome_of, score_against)
from lexer import arity_ok, bounded_int, decode_sport, valid_id, valid_team
import metrics


def register(registry, args):
    """Create a fresh fixture after syntax, id, team and sport validation."""
    if not arity_ok(args, 4):
        return ["ERR SYNTAX"]
    mid, sport_token, home, away = args
    if not valid_id(mid) or not valid_team(home) or not valid_team(away):
        return ["ERR SYNTAX"]
    sport, error = decode_sport(sport_token)
    if error is not None:
        return ["ERR " + error]
    if not registry.add(build_match(mid, sport, home, away)):
        return ["ERR DUPLICATE_ID"]
    return ["OK REGISTER " + mid]


def feature(registry, args):
    """Overwrite the four model inputs while the fixture is still open."""
    if not arity_ok(args, 5):
        return ["ERR SYNTAX"]
    match = registry.get(args[0])
    if match is None:
        return ["ERR NOT_FOUND"]
    if match.status == STATUS_RESOLVED:
        return ["ERR ALREADY_RESOLVED"]
    limits = ((0, FORM_MAX), (0, FORM_MAX), (0, ADVANTAGE_MAX), (0, FORM_MAX))
    values = []
    for token, (low, high) in zip(args[1:], limits):
        value, error = bounded_int(token, low, high)
        if error is not None:
            return ["ERR " + error]
        values.append(value)
    match.form_home, match.form_away, match.advantage, match.h2h = values
    if match.status != STATUS_PENDING:
        apply_prediction(match)
    return ["OK FEATURE " + match.mid]


def predict(registry, args):
    """Recompute probabilities; allowed on PENDING and PREDICTED fixtures."""
    if not arity_ok(args, 1):
        return ["ERR SYNTAX"]
    match = registry.get(args[0])
    if match is None:
        return ["ERR NOT_FOUND"]
    if match.status == STATUS_RESOLVED:
        return ["ERR ALREADY_RESOLVED"]
    apply_prediction(match)
    return [metrics.format_prediction(match)]


def result(registry, args):
    """Record final goals, score the prediction and close the fixture."""
    if not arity_ok(args, 3):
        return ["ERR SYNTAX"]
    match = registry.get(args[0])
    if match is None:
        return ["ERR NOT_FOUND"]
    if match.status == STATUS_PENDING:
        return ["ERR NOT_PREDICTED"]
    if match.status == STATUS_RESOLVED:
        return ["ERR ALREADY_RESOLVED"]
    goals_home, error = bounded_int(args[1], 0, 99)
    if error is not None:
        return ["ERR " + error]
    goals_away, error = bounded_int(args[2], 0, 99)
    if error is not None:
        return ["ERR " + error]
    match.goals_home = goals_home
    match.goals_away = goals_away
    match.outcome = outcome_of(goals_home, goals_away)
    match.score, match.hit = score_against(match, match.outcome)
    match.status = STATUS_RESOLVED
    return [metrics.format_result(match)]
