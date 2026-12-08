"""Table-driven stdin/stdout CLI router and lifecycle loop."""
import sys
from typing import Dict, List

from domain import DomainError, MODES, build_trip
from journal import JournalLog
from lexer import LexError, optional_keys, parse_int, parse_pairs, parse_token, require_exact, tokenize
from metrics import format_filter, format_plan, format_report
from ops import OperationEngine
from registry import Repository
from search import filter_trips, plan_best

REGISTER_KEYS = (
    "id", "origin", "destination", "mode", "distance_m",
    "duration_min", "cost_cents", "seats",
)


def _filter_args(pairs: Dict[str, str]) -> Dict[str, object]:
    optional_keys(pairs, ("mode", "origin", "destination", "max_duration", "max_cost"))
    criteria: Dict[str, object] = {}
    if "mode" in pairs:
        if pairs["mode"] not in MODES:
            raise LexError("ERR BAD_ARG")
        criteria["mode"] = pairs["mode"]
    for key in ("origin", "destination"):
        if key in pairs:
            criteria[key] = parse_token(pairs[key])
    if "max_duration" in pairs:
        criteria["max_duration"] = parse_int(pairs["max_duration"], 1, 10000)
    if "max_cost" in pairs:
        criteria["max_cost"] = parse_int(pairs["max_cost"], 0, 10000000)
    return criteria


def _plan_args(pairs: Dict[str, str]) -> Dict[str, object]:
    require_exact(pairs, ("origin", "destination", "max_duration", "budget_cents"))
    return {
        "origin": parse_token(pairs["origin"]),
        "destination": parse_token(pairs["destination"]),
        "max_duration": parse_int(pairs["max_duration"], 1, 10000),
        "budget": parse_int(pairs["budget_cents"], 0, 10000000),
    }


def dispatch(engine: OperationEngine, command: str, tokens: List[str]) -> List[str]:
    """Execute one parsed command or raise a coded protocol error."""
    pairs = parse_pairs(tokens)
    if command == "REGISTER":
        require_exact(pairs, REGISTER_KEYS)
        return [f"OK REGISTER {engine.register(pairs)}"]
    if command == "UPDATE":
        optional_keys(pairs, ("id", "mode", "duration_min", "cost_cents", "seats"))
        return [f"OK UPDATE {engine.update(pairs)}"]
    if command == "REMOVE":
        require_exact(pairs, ("id",))
        return [f"OK REMOVE {engine.remove(pairs)}"]
    if command == "ROLLBACK":
        require_exact(pairs, ("steps",))
        return [f"OK ROLLBACK {engine.rollback(pairs)}"]
    if command == "FILTER":
        selected = filter_trips(engine.repo.all_trips(), _filter_args(pairs))
        return format_filter(selected)
    if command == "PLAN":
        args = _plan_args(pairs)
        best = plan_best(
            engine.repo.all_trips(), args["origin"], args["destination"],
            args["max_duration"], args["budget"],
        )
        if best is None:
            raise DomainError("ERR NO_PLAN")
        return format_plan(best[0], best[1])
    if command == "REPORT":
        optional_keys(pairs, ("mode",))
        trips = engine.repo.all_trips()
        if "mode" in pairs:
            if pairs["mode"] not in MODES:
                raise LexError("ERR BAD_ARG")
            trips = [trip for trip in trips if trip.mode == pairs["mode"]]
        return format_report(trips)
    raise LexError("ERR UNKNOWN_CMD")


def run() -> int:
    """Process lines until EOF or an explicit exit command."""
    repo = Repository()
    engine = OperationEngine(repo, JournalLog())
    for line in sys.stdin:
        if not line.strip():
            continue
        tokens = tokenize(line)
        command = tokens[0].upper()
        if command in ("EXIT", "QUIT"):
            return 0
        try:
            lines = dispatch(engine, command, tokens[1:])
            for output in lines:
                print(output)
        except (LexError, DomainError) as exc:
            print(exc.code)
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
