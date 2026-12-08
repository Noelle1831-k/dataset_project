"""Command table and stdin-to-stdout loop for the arena engine."""
import sys
from domain import GEAR_NAMES, ROLE_NAMES
from journal import JournalLog
from lexer import check_keys, normalize_command, parse_int, parse_kv, tokenize
from metrics import (MetricsCalculator, render_player, render_rank,
                     render_row)
from ops import OperationEngine
from registry import Registry
from search import filter_players, leaderboard, sort_players, top_k


def report(registry, args):
    """Dispatch REPORT sub-modes without mutating arena state."""
    allowed = ["id", "mode", "role", "status", "min_score", "min_hp",
               "max_hp", "sort", "top"]
    error = check_keys(args, [], allowed)
    if error:
        return None, error
    if "id" in args:
        if len(args) != 1:
            return None, "BAD_ARG"
        player = registry.find(args["id"])
        if player is None:
            return None, "NO_PLAYER"
        return [render_player(player)], None
    mode = args.get("mode", "summary").lower()
    if mode == "summary":
        if set(args) - {"mode"}:
            return None, "BAD_ARG"
        calc = MetricsCalculator(registry.players.values())
        top = leaderboard(registry.players.values(), 1)
        head = ("REPORT mode=summary tick=%d players=%d alive=%d kos=%d "
                "mean_score=%d median_score=%d top=%s"
                % (registry.tick, registry.count(), registry.alive_count(),
                   registry.total_kos(), calc.mean(), calc.median(),
                   top[0].pid if top else "-"))
        return [head], None
    if mode == "stats":
        if set(args) - {"mode"}:
            return None, "BAD_ARG"
        calc = MetricsCalculator(registry.players.values())
        return [("REPORT mode=stats players=%d mean_score=%d median_score=%d "
                 "p90_score=%d top_score=%d"
                 % (registry.count(), calc.mean(), calc.median(), calc.p90(),
                    calc.top_score()))], None
    if mode == "leaderboard":
        if set(args) - {"mode", "top"}:
            return None, "BAD_ARG"
        limit = 3
        if "top" in args:
            limit, error = parse_int(args["top"], 1, 20)
            if error:
                return None, error
        rows = leaderboard(registry.players.values(), limit)
        lines = ["REPORT mode=leaderboard count=%d shown=%d"
                 % (registry.count(), len(rows))]
        for index, player in enumerate(rows, 1):
            lines.append(render_rank(index, player))
        return lines, None
    if mode == "filter":
        role = args.get("role")
        if role is not None:
            role = role.upper()
            if role not in ROLE_NAMES:
                return None, "UNKNOWN_ROLE"
        status = args.get("status", "any").lower()
        if status not in ("any", "alive", "ko"):
            return None, "BAD_FILTER"
        sort_mode = args.get("sort", "score").lower()
        if sort_mode not in ("score", "kos", "hp", "id"):
            return None, "BAD_SORT"
        min_score = None
        if "min_score" in args:
            min_score, error = parse_int(args["min_score"], 0, 1000000)
            if error:
                return None, error
        min_hp = None
        if "min_hp" in args:
            min_hp, error = parse_int(args["min_hp"], 0, 1000)
            if error:
                return None, error
        max_hp = None
        if "max_hp" in args:
            max_hp, error = parse_int(args["max_hp"], 0, 1000)
            if error:
                return None, error
        if min_hp is not None and max_hp is not None and min_hp > max_hp:
            return None, "BAD_FILTER"
        selected = filter_players(registry.players.values(), role, status,
                                  min_score, min_hp, max_hp)
        if "top" in args:
            limit, error = parse_int(args["top"], 1, 20)
            if error:
                return None, error
            selected = top_k(selected, limit, sort_mode)
        else:
            selected = sort_players(selected, sort_mode)
        lines = ["REPORT mode=filter count=%d shown=%d"
                 % (len(filter_players(registry.players.values(), role,
                                       status, min_score, min_hp, max_hp)),
                    len(selected))]
        for index, player in enumerate(selected, 1):
            lines.append(render_row(index, player))
        return lines, None
    return None, "BAD_MODE"


def handle(engine, command, args):
    """Route one parsed command; report mode also needs registry access."""
    if command == "INIT":
        return engine.init(args)
    if command == "REGISTER":
        return engine.register(args)
    if command == "EQUIP":
        return engine.equip(args)
    if command == "STRIKE":
        return engine.strike(args)
    if command == "STEP":
        return engine.step(args)
    if command == "ROLLBACK":
        return engine.rollback(args)
    if command == "REPORT":
        return report(engine.registry, args)
    return None, "UNKNOWN_COMMAND"


def main():
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        command = normalize_command(tokens[0])
        if not command:
            print("ERR BAD_SYNTAX")
            continue
        args, error = parse_kv(tokens[1:])
        if error:
            print("ERR " + error)
            continue
        if command in ("EXIT", "QUIT"):
            if args:
                print("ERR BAD_ARG")
                continue
            print("BYE")
            break
        try:
            lines, error = handle(engine, command, args)
        except (ValueError, TypeError, KeyError, IndexError):
            lines, error = None, "BAD_ARG"
        if error:
            print("ERR " + error)
            continue
        if isinstance(lines, str):
            lines = [lines]
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
