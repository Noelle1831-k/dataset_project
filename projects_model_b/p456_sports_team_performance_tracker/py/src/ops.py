"""State-changing operations, policy validation and rollback entry points."""

from lexer import TokenError, decode_int, require_args, validate_league, validate_team
from domain import apply_match, create_team, validate_result


def _exact(args, names):
    require_args(args, names)
    for key in args:
        if key not in names:
            raise TokenError("ARG", key)


def _int_arg(args, key, low, high):
    value = decode_int(args.get(key))
    if value is None:
        raise TokenError("ARG", key)
    if value < low or value > high:
        raise TokenError("RANGE", key)
    return value


def register(registry, journal, args):
    _exact(args, ("team", "league"))
    name = validate_team(args["team"])
    league = validate_league(args["league"])
    if registry.exists(name):
        raise TokenError("EXISTS", "team=" + name)
    registry.add(create_team(name, league))
    journal.record_create(name)
    return "OK REGISTER team=%s league=%s" % (name, league)


def amend(registry, journal, args):
    _exact(args, ("team", "league"))
    name = validate_team(args["team"])
    league = validate_league(args["league"])
    team = registry.get(name)
    if team is None:
        raise TokenError("NOT_FOUND", "team=" + name)
    old_league = team.league
    team.league = league
    journal.record_update(name, old_league)
    return "OK AMEND team=%s league=%s" % (name, league)


def record(registry, journal, args):
    _exact(args, ("team", "goals", "assists", "shots", "possession", "result"))
    name = validate_team(args["team"])
    team = registry.get(name)
    if team is None:
        raise TokenError("NOT_FOUND", "team=" + name)
    goals = _int_arg(args, "goals", 0, 99)
    assists = _int_arg(args, "assists", 0, 99)
    shots = _int_arg(args, "shots", 0, 99)
    possession = _int_arg(args, "possession", 0, 100)
    result = args["result"]
    if not validate_result(result):
        raise TokenError("ARG", "result")
    if goals > shots:
        raise TokenError("ARG", "goals>shots")
    old_last = apply_match(team, goals, assists, shots, possession, result)
    journal.record_match(name, goals, assists, shots, possession, result, old_last)
    return "OK RECORD team=%s goals=%d points=%d matches=%d" % (
        name, goals, team.points, team.matches)


def rollback(registry, journal, args):
    _exact(args, ("steps",))
    steps = _int_arg(args, "steps", 1, 4096)
    if journal.size() == 0:
        raise TokenError("EMPTY")
    undone = journal.rollback(registry, steps)
    return "OK ROLLBACK requested=%d undone=%d journal=%d" % (
        steps, undone, journal.size())
