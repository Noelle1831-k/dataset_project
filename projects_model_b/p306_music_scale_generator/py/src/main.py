"""Command router and stdin-to-stdout loop for the scale laboratory."""
import sys
from typing import Dict, List

from lexer import CommandError, id_arg, require_keys, tokenize
from metrics import (render_created, render_filter, render_inspect, render_leaderboard,
                     render_removed, render_rollback, render_transposed)
from ops import OperationEngine
from search import filter_entities, rank_entities


def inspect_command(engine: OperationEngine, params: Dict[str, str]) -> List[str]:
    """Resolve an inspection without modifying state."""
    require_keys(params, ("id",), ("id",))
    entity = engine.registry.require(id_arg(params))
    return render_inspect(entity)


def dispatch(engine: OperationEngine, verb: str, params: Dict[str, str]) -> List[str]:
    """Route one valid verb to its domain service and renderer."""
    if verb == "CREATE":
        return render_created(engine.create(params))
    if verb == "TRANSPOSE":
        return render_transposed(engine.transpose(params))
    if verb == "REMOVE":
        return render_removed(engine.remove(params))
    if verb == "ROLLBACK":
        return render_rollback(engine.rollback(params))
    if verb == "FILTER":
        return render_filter(filter_entities(engine.registry, params))
    if verb == "LEADERBOARD":
        matches, top, limit = rank_entities(engine.registry, params)
        return render_leaderboard(matches, top, limit)
    if verb == "INSPECT":
        return inspect_command(engine, params)
    raise CommandError("SYNTAX")


def run() -> int:
    """Process every input line, recovering from command-level errors."""
    engine = OperationEngine()
    for raw_line in sys.stdin:
        if not raw_line.strip():
            continue
        try:
            verb, params = tokenize(raw_line)
            if verb in ("EXIT", "QUIT"):
                break
            for line in dispatch(engine, verb, params):
                print(line)
        except CommandError as error:
            print("ERR {}".format(error.code))
        except Exception:
            print("ERR INTERNAL")
    return 0


if __name__ == "__main__":
    sys.exit(run())
