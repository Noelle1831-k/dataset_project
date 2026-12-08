"""Battlefield Showdown stdin-to-stdout command router."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import domain
import journal
import lexer
import metrics
import ops
import registry
import search


def build_engine():
    """Wire the repository, journal and operations service."""
    repo = registry.Registry()
    log = journal.JournalLog()
    return repo, ops.OperationEngine(repo, log)


def query_units(repo, args):
    """Decode UNITS view filters and render matching records."""
    team, err = lexer.read_enum(args, "team", domain.TEAMS, False, None)
    if err:
        return None, err
    status, err = lexer.read_enum(args, "status",
                                  ("ACTIVE", "DOWN"), False, None)
    if err:
        return None, err
    weapon, err = lexer.read_enum(args, "weapon", domain.WEAPONS, False, None)
    if err:
        return None, err
    min_hp, err = lexer.read_int(args, "min_hp", 0, 1000, False, None)
    if err:
        return None, err
    sort_key, err = lexer.read_enum(args, "sort", search.SORT_KEYS, False, "ID")
    if err:
        return None, err
    order, err = lexer.read_enum(args, "order", ("ASC", "DESC"), False, "ASC")
    if err:
        return None, err
    limit, err = lexer.read_int(args, "limit", 1, 100, False, 50)
    if err:
        return None, err
    kept = search.filter_units(repo.all_units(), team, status, weapon, min_hp)
    kept = search.sort_units(kept, sort_key, order == "DESC")[:limit]
    lines = [metrics.format_unit(unit) for unit in kept]
    lines.append("COUNT view=UNITS n=%d" % len(kept))
    return lines, None


def handle_query(repo, engine, args):
    """Dispatch one of the four read-only query projections."""
    allowed = {"view", "team", "status", "weapon", "min_hp", "sort",
               "order", "limit"}
    err = lexer.ensure_keys(args, allowed)
    if err:
        return [err]
    view, err = lexer.read_enum(args, "view",
                                ("STATE", "UNITS", "TEAM", "ZONES"))
    if err:
        return [err]
    if view == "STATE":
        if len(args) != 1:
            return ["ERR ARG"]
        return [engine.status_line()]
    if view == "ZONES":
        if len(args) != 1:
            return ["ERR ARG"]
        lines = []
        for name in domain.ZONE_NAMES:
            zone = repo.zones[name]
            lines.append("ZONE name=%s pressure=%d holder=%s" %
                         (name, zone["pressure"], zone["holder"]))
        return lines
    if view == "TEAM":
        team, err = lexer.read_enum(args, "team", domain.TEAMS, False, None)
        if err:
            return [err]
        if len(args) > 2:
            return ["ERR ARG"]
        sides = (team,) if team else domain.TEAMS
        return [metrics.format_team(repo, side) for side in sides]
    lines, err = query_units(repo, args)
    return [err] if err else lines


def handle_report(repo, args):
    """Validate and render the metric leaderboard."""
    err = lexer.ensure_keys(args, {"metric", "limit"})
    if err:
        return [err]
    if not repo.units:
        return ["ERR EMPTY"]
    metric, err = lexer.read_enum(args, "metric", search.SORT_KEYS,
                                  False, "DAMAGE")
    if err:
        return [err]
    limit, err = lexer.read_int(args, "limit", 1, 20, False, 5)
    if err:
        return [err]
    return metrics.report_lines(repo, metric, limit)


def dispatch(repo, engine, verb, args):
    """Route one parsed command; return lines plus a continue/stop flag."""
    if verb in ("EXIT", "QUIT"):
        if args:
            return ["ERR ARG"], True
        return [], True
    if verb == "INIT":
        allowed = {"unit", "team", "weapon", "hp", "armor"}
        if lexer.ensure_keys(args, allowed):
            return ["ERR SYNTAX"], False
        callsign, err = lexer.read_callsign(args, "unit")
        if err:
            return [err], False
        team, err = lexer.read_enum(args, "team", domain.TEAMS)
        if err:
            return [err], False
        weapon, err = lexer.read_enum(args, "weapon", domain.WEAPONS)
        if err:
            return [err], False
        hp, err = lexer.read_int(args, "hp", 100, 1000, False, 300)
        if err:
            return [err], False
        armor, err = lexer.read_int(args, "armor", 0, 80, False, 20)
        if err:
            return [err], False
        result = engine.initialize(callsign, team, weapon, hp, armor)
    elif verb == "ENGAGE":
        if lexer.ensure_keys(args, {"attacker", "target", "tactic"}):
            return ["ERR SYNTAX"], False
        attacker, err = lexer.read_callsign(args, "attacker")
        if err:
            return [err], False
        target, err = lexer.read_callsign(args, "target")
        if err:
            return [err], False
        tactic, err = lexer.read_enum(args, "tactic", domain.TACTICS,
                                      False, "ASSAULT")
        if err:
            return [err], False
        result = engine.engage(attacker, target, tactic)
    elif verb == "SECURE":
        if lexer.ensure_keys(args, {"unit", "zone"}):
            return ["ERR SYNTAX"], False
        callsign, err = lexer.read_callsign(args, "unit")
        if err:
            return [err], False
        zone, err = lexer.read_enum(args, "zone", domain.ZONE_NAMES)
        if err:
            return [err], False
        result = engine.secure(callsign, zone)
    elif verb == "ROLLBACK":
        if lexer.ensure_keys(args, {"steps"}):
            return ["ERR SYNTAX"], False
        steps, err = lexer.read_int(args, "steps", 1, 64)
        if err:
            return [err], False
        result = engine.rollback(steps)
    elif verb == "QUERY":
        return handle_query(repo, engine, args), False
    elif verb == "REPORT":
        return handle_report(repo, args), False
    else:
        return ["ERR UNKNOWN_CMD"], False
    if result["ok"]:
        return result["lines"], False
    return [result["code"]], False


def run(lines):
    """Process a finite command stream and keep recovery deterministic."""
    repo, engine = build_engine()
    output = []
    for line in lines:
        verb, args, err = lexer.parse_line(line)
        if err:
            output.append(err)
            continue
        if verb is None:
            continue
        emitted, stop = dispatch(repo, engine, verb, args)
        output.extend(emitted)
        if stop:
            break
    return output


def main():
    """Read all standard input before emitting canonical output lines."""
    data = sys.stdin.read().splitlines()
    for line in run(data):
        print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
