"""stdin-to-stdout command loop for SportsTeamStats."""

import sys

import metrics
import search
from lexer import LexError, parse_id_text, parse_int, parse_pairs, split_command, validate_keys
from ops import OperationEngine

MUTATING = {"REGISTER", "RECORD", "UPDATE", "REMOVE", "ROLLBACK"}


def handle(engine, command, args):
    """Route one non-empty line and return output lines or a stop flag."""
    if command in ("EXIT", "QUIT"):
        if args:
            raise LexError("ARG")
        return [], True
    pairs = parse_pairs(args)
    if command == "REGISTER":
        return engine.register(pairs), False
    if command == "RECORD":
        return engine.record(pairs), False
    if command == "UPDATE":
        return engine.update(pairs), False
    if command == "REMOVE":
        return engine.remove(pairs), False
    if command == "ROLLBACK":
        return engine.rollback(pairs), False
    if command == "REPORT":
        validate_keys(pairs, (), ("team",))
        if "team" in pairs:
            team_id = parse_id_text(pairs["team"])
            team = engine.registry.get(team_id)
            if team is None:
                raise LexError("NOT_FOUND")
            return [metrics.render_team(metrics.aggregate(team))], False
        return metrics.render_all(engine.registry), False
    if command == "RANK":
        validate_keys(pairs, ("metric",), ("top", "min_games", "min_possession"))
        metric = pairs["metric"].lower()
        if metric not in search.METRICS:
            raise LexError("ARG")
        top = parse_int(pairs.get("top", "10"), 1, 100)
        min_games = parse_int(pairs.get("min_games", "0"), 0, 999)
        min_possession = parse_int(pairs.get("min_possession", "0"), 0, 100)
        rows = search.rank_teams(engine.registry, metric, top, min_games,
                                 min_possession)
        return metrics.render_rank(metric, rows), False
    raise LexError("UNKNOWN_CMD")


def main():
    """Process complete input lines and always exit successfully."""
    engine = OperationEngine()
    for raw in sys.stdin:
        parsed = split_command(raw)
        if parsed is None:
            continue
        command, args = parsed
        try:
            lines, stop = handle(engine, command, args)
            for line in lines:
                print(line)
            if stop:
                break
        except LexError as error:
            print("ERR " + error.code)
        except Exception:
            print("ERR INTERNAL")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
