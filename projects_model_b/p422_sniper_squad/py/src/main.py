"""stdin/stdout command router for the Sniper Squad deterministic engine."""

import sys

from lexer import bounded_int, exact_keys, parse_kv, token_id, tokenize
from registry import Registry
from ops import OperationEngine
from journal import JournalLog
from search import leaderboard, select_snipers
import metrics


def _report(pairs, registry):
    if "mode" not in pairs:
        exact_keys(pairs, ())
        return [metrics.summary_line(registry)]
    mode = pairs["mode"].lower()
    if mode == "summary":
        exact_keys(pairs, ("mode",))
        return [metrics.summary_line(registry)]
    if mode == "filter":
        exact_keys(pairs, ("mode", "field"), ("min", "max", "order", "limit"))
        field = pairs.get("field", "skill")
        low = bounded_int(pairs.get("min", "0"), -1, 1000)
        high = bounded_int(pairs.get("max", "100"), -1, 1000)
        order = pairs.get("order", "desc").lower()
        if order not in ("asc", "desc"):
            raise ValueError("range")
        limit = bounded_int(pairs.get("limit", "5"), 1, 20)
        total, page = select_snipers(list(registry.snipers.values()), field, low, high, order == "desc", limit)
        return [f"REPORT mode=filter count={total}"] + [metrics.render_sniper(s) for s in page]
    if mode == "leaderboard":
        exact_keys(pairs, ("mode",), ("field", "limit"))
        field = pairs.get("field", "skill")
        limit = bounded_int(pairs.get("limit", "3"), 1, 20)
        total, page = leaderboard(list(registry.snipers.values()), field, limit)
        return [f"REPORT mode=leaderboard count={total}"] + [metrics.render_sniper(s) for s in page]
    if mode == "query":
        exact_keys(pairs, ("mode", "id"))
        sniper = registry.sniper(token_id(pairs["id"]))
        if sniper is None:
            raise ValueError("not_found")
        return [metrics.render_sniper(sniper)]
    if mode == "mission":
        exact_keys(pairs, ("mode", "id"))
        mission = registry.mission(token_id(pairs["id"]))
        if mission is None:
            raise ValueError("not_found")
        return [metrics.render_mission(mission)]
    raise ValueError("syntax")


def handle(raw_line, registry, journal, operations):
    tokens = tokenize(raw_line)
    if not tokens:
        return [], False
    command = tokens[0].upper()
    if command in ("EXIT", "QUIT"):
        return [], True
    try:
        pairs = parse_kv(tokens[1:])
        if command == "INIT":
            lines = operations.init(pairs)
        elif command == "RECRUIT":
            lines = operations.recruit(pairs)
        elif command == "MISSION":
            lines = operations.mission(pairs)
        elif command == "ASSIGN":
            lines = operations.assign(pairs)
        elif command == "FIRE":
            lines = operations.fire(pairs)
        elif command == "REPORT":
            if not registry.initialized:
                raise ValueError("no_init")
            lines = _report(pairs, registry)
        elif command == "ROLLBACK":
            if not registry.initialized:
                raise ValueError("no_init")
            exact_keys(pairs, (), ("steps",))
            steps = bounded_int(pairs.get("steps", "1"), 1, 1000000)
            restored, history = journal.rollback(steps)
            registry.restore(restored)
            lines = [
                f"OK ROLLBACK steps={steps} budget={registry.budget} "
                f"snipers={len(registry.snipers)} missions={len(registry.missions)} history={history - steps}"
            ]
        else:
            raise ValueError("unknown_cmd")
    except ValueError as issue:
        return [f"ERR {str(issue).upper()}"], False
    return lines, False


def main():
    registry = Registry()
    journal = JournalLog()
    operations = OperationEngine(registry, journal)
    for line in sys.stdin:
        if not line.strip():
            continue
        lines, stop = handle(line, registry, journal, operations)
        for output in lines:
            print(output)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
