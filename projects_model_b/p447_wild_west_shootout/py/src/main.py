"""Command router and deterministic stdin-to-stdout game loop."""

import sys

from domain import DomainError
from lexer import LexError, command_and_args, parse_int, require_keys
from metrics import render_filter, render_leaderboard
from ops import build_engine
from search import filter_entries, leaderboard


def handle(command, args, engine):
    """Dispatch one command and return output lines plus a stop flag."""
    if command in ("EXIT", "QUIT"):
        if args:
            raise LexError("SYNTAX")
        return [], True
    if command == "REGISTER":
        require_keys(args, ("id", "name", "role", "hp", "ammo", "acc", "bounty"),
                    ("weapon",))
        entity = engine.register(args)
        return [f"OK REGISTER {entity.ident} role={entity.role} "
                f"score={entity.score()}"], False
    if command == "ENGAGE":
        require_keys(args, ("id", "target", "weapon", "shots", "distance"))
        attacker, target, hits, damage, shots = engine.engage(args)
        return [f"OK ENGAGE {attacker.ident}->{target.ident} "
                f"shots={shots} hits={hits} damage={damage} "
                f"target_hp={target.hp} status={target.status}"], False
    if command == "UPDATE":
        require_keys(args, ("id", "field", "value"))
        entity, field, value = engine.update(args)
        return [f"OK UPDATE {entity.ident} {field}={value}"], False
    if command == "REMOVE":
        require_keys(args, ("id",))
        entity = engine.remove(args)
        return [f"OK REMOVE {entity.ident}"], False
    if command == "ROLLBACK":
        require_keys(args, ("steps",))
        steps = parse_int(args["steps"], 1, 100)
        remaining = engine.rollback(steps)
        return [f"OK ROLLBACK steps={steps} remaining={remaining}"], False
    if command == "FILTER":
        require_keys(args, (), ("role", "weapon", "status", "min_hp", "max_hp",
                                "sort", "order", "limit"))
        entities, _limit = filter_entries(engine.registry.all(), args)
        return render_filter(entities), False
    if command == "LEADERBOARD":
        require_keys(args, ("metric",), ("limit",))
        metric = args["metric"].lower()
        limit = parse_int(args.get("limit", "5"), 1, 50)
        rows = leaderboard(engine.registry.all(), metric, limit)
        return render_leaderboard(metric, rows), False
    raise LexError("CMD")


def run():
    """Read commands until EOF or an explicit quit token."""
    engine = build_engine()
    for raw in sys.stdin:
        try:
            parsed = command_and_args(raw)
            if parsed is None:
                continue
            command, args = parsed
            lines, stop = handle(command, args, engine)
            for line in lines:
                print(line)
            if stop:
                break
        except (LexError, DomainError) as error:
            print(f"ERR {error.code}")
        except Exception:
            print("ERR INTERNAL")
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
