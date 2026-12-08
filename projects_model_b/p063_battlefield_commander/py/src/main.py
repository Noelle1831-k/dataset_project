"""Battlefield command router and stdin-to-stdout protocol loop."""

import sys
from typing import Any, Dict, Optional, Tuple

from domain import GameState, STANCES, TERRAIN_FACTOR, UNIT_TYPES
from journal import JournalLog
from lexer import exact_keys, in_range, lex_line, parse_int, valid_id
from metrics import build_summary, format_report, format_squad
from ops import OperationEngine
from registry import Registry
from search import query


def optional_int(args: Dict[str, str], key: str, low: int, high: int) -> Tuple[Optional[int], bool]:
    """Decode an optional bounded integer; absent is valid and yields None."""
    if key not in args:
        return None, True
    value = parse_int(args[key])
    if not in_range(value, low, high):
        return None, False
    return value, True


def parse_init(args: Dict[str, str]) -> Tuple[Optional[Dict[str, Any]], bool]:
    """Validate the complete INIT argument set."""
    if not exact_keys(args, ("terrain", "supplies", "morale")):
        return None, False
    if args["terrain"] not in TERRAIN_FACTOR:
        return None, False
    supplies, ok1 = optional_int(args, "supplies", 0, 1000)
    morale, ok2 = optional_int(args, "morale", 0, 100)
    if not (ok1 and ok2):
        return None, False
    return {"terrain": args["terrain"], "supplies": supplies, "morale": morale}, True


def parse_register(args: Dict[str, str]) -> Tuple[Optional[Dict[str, Any]], bool]:
    """Validate a full squad registration packet."""
    if not exact_keys(args, ("id", "type", "strength", "sector", "stance")):
        return None, False
    if not valid_id(args["id"]) or args["type"] not in UNIT_TYPES or args["stance"] not in STANCES:
        return None, False
    strength, ok1 = optional_int(args, "strength", 1, 1000)
    sector, ok2 = optional_int(args, "sector", 1, 9)
    if not (ok1 and ok2):
        return None, False
    return {"sid": args["id"], "unit": args["type"], "strength": strength,
            "sector": sector, "stance": args["stance"]}, True


def parse_update(args: Dict[str, str]) -> Tuple[Optional[Dict[str, Any]], bool]:
    """Validate an update with at least one editable property."""
    if not exact_keys(args, ("id",), ("strength", "sector", "stance")):
        return None, False
    if not valid_id(args["id"]):
        return None, False
    if "stance" in args and args["stance"] not in STANCES:
        return None, False
    changes: Dict[str, Any] = {}
    strength, ok1 = optional_int(args, "strength", 1, 1000)
    sector, ok2 = optional_int(args, "sector", 1, 9)
    if not (ok1 and ok2):
        return None, False
    if strength is not None:
        changes["strength"] = strength
    if sector is not None:
        changes["sector"] = sector
    if "stance" in args:
        changes["stance"] = args["stance"]
    if not changes:
        return None, False
    return {"sid": args["id"], "changes": changes}, True


def parse_filter(args: Dict[str, str]) -> Tuple[Optional[Dict[str, Any]], bool]:
    """Validate optional predicates plus ordering and top-K controls."""
    allowed = ("type", "stance", "sector", "min_strength", "max_strength", "sort", "top")
    if not exact_keys(args, (), allowed):
        return None, False
    if "type" in args and args["type"] not in UNIT_TYPES:
        return None, False
    if "stance" in args and args["stance"] not in STANCES:
        return None, False
    sector, ok1 = optional_int(args, "sector", 1, 9)
    low, ok2 = optional_int(args, "min_strength", 0, 1000)
    high, ok3 = optional_int(args, "max_strength", 0, 1000)
    top, ok4 = optional_int(args, "top", 1, 50)
    if not (ok1 and ok2 and ok3 and ok4):
        return None, False
    if low is not None and high is not None and low > high:
        return None, False
    mode = args.get("sort", "score")
    if mode not in ("name", "strength", "score"):
        return None, False
    filters: Dict[str, Any] = {}
    for key in ("type", "stance"):
        if key in args:
            filters[key] = args[key]
    if sector is not None:
        filters["sector"] = sector
    if low is not None:
        filters["min_strength"] = low
    if high is not None:
        filters["max_strength"] = high
    return {"filters": filters, "mode": mode, "top": top}, True


def run_command(engine: OperationEngine, state: GameState, registry: Registry,
                line: str) -> Tuple[list, bool]:
    """Parse and dispatch one non-blank line into canonical response lines."""
    parsed = lex_line(line)
    if not parsed["ok"]:
        return [f"ERR {parsed['code']}"], False
    cmd, args = parsed["cmd"], parsed["args"]
    if cmd in ("EXIT", "QUIT"):
        if args:
            return ["ERR ARG"], False
        return [], True
    if cmd == "INIT":
        packet, ok = parse_init(args)
        if not ok:
            return ["ERR ARG"], False
        good, _, payload = engine.initialize(packet["terrain"], packet["supplies"], packet["morale"])
        return [f"OK INIT terrain={payload['terrain']} supplies={payload['supplies']} morale={payload['morale']}"], False
    if cmd not in ("REGISTER", "UPDATE", "ENGAGE", "ROLLBACK", "FILTER", "REPORT"):
        return ["ERR UNKNOWN"], False
    if not state.initialized:
        return ["ERR STATE"], False
    if cmd == "REGISTER":
        packet, ok = parse_register(args)
        if not ok:
            return ["ERR ARG"], False
        good, code, p = engine.register(packet["sid"], packet["unit"], packet["strength"], packet["sector"], packet["stance"])
        if not good:
            return [f"ERR {code}"], False
        return [f"OK REGISTER id={p['id']} type={p['type']} strength={p['strength']} sector={p['sector']} stance={p['stance']} total={p['total']}"], False
    if cmd == "UPDATE":
        packet, ok = parse_update(args)
        if not ok:
            return ["ERR ARG"], False
        good, code, p = engine.update(packet["sid"], packet["changes"])
        if not good:
            return [f"ERR {code}"], False
        return [f"OK UPDATE id={p['id']} strength={p['strength']} sector={p['sector']} stance={p['stance']} total={p['total']}"], False
    if cmd == "ENGAGE":
        if not exact_keys(args, ("sector", "enemy")):
            return ["ERR ARG"], False
        sector, ok1 = optional_int(args, "sector", 1, 9)
        enemy, ok2 = optional_int(args, "enemy", 1, 1000)
        if not (ok1 and ok2):
            return ["ERR ARG"], False
        good, code, p = engine.engage(sector, enemy)
        if not good:
            return [f"ERR {code}"], False
        return [f"OK ENGAGE sector={p['sector']} enemy={p['enemy']} result={p['result']} force={p['force']} enemy_power={p['enemy_power']} casualties={p['casualties']} routed={p['routed']} supplies={p['supplies']} morale={p['morale']} battles={p['battles']}"], False
    if cmd == "ROLLBACK":
        if not exact_keys(args, ("steps",)):
            return ["ERR ARG"], False
        steps, ok = optional_int(args, "steps", 1, 50)
        if not ok:
            return ["ERR ARG"], False
        good, code, p = engine.rollback(steps)
        if not good:
            return [f"ERR {code}"], False
        return [f"OK ROLLBACK steps={p['steps']} depth={p['depth']} total={p['total']} supplies={p['supplies']} morale={p['morale']}"], False
    if cmd == "FILTER":
        packet, ok = parse_filter(args)
        if not ok:
            return ["ERR ARG"], False
        rows = query(registry, packet["filters"], packet["mode"], packet["top"])
        return [f"OK FILTER count={len(rows)}"] + [format_squad(row) for row in rows], False
    if args:
        return ["ERR ARG"], False
    summary = build_summary(state, list(registry.squads.values()))
    return [format_report(summary)], False


def main() -> int:
    """Run the line protocol until EXIT, QUIT, or EOF."""
    state = GameState()
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(state, registry, journal)
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        lines, stop = run_command(engine, state, registry, line)
        for out in lines:
            print(out)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
