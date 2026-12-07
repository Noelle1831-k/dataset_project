"""Table-driven stdin/stdout router for the dice-tower simulator."""

import sys

import lexer
import metrics
import search
from journal import JournalLog
from ops import OperationEngine
from registry import Registry

INIT_KEYS = {"seed", "players", "dice", "sides"}
FILTER_KEYS = {"player", "min", "max", "order", "limit"}


def emit(lines):
    """Write one response block without trailing whitespace."""
    for line in lines:
        print(line)


def dispatch(engine, registry, command, tokens):
    """Execute one parsed command and return response lines or None to stop."""
    if command in ("QUIT", "EXIT"):
        if tokens:
            return ["ERR ARG"]
        return None
    if command == "INIT":
        pairs, error = lexer.decode_args(tokens, INIT_KEYS)
        return ["ERR " + error] if error else engine.initialize(pairs)
    if command == "ROLL":
        return ["ERR ARG"] if tokens else engine.roll()
    if command == "UNDO":
        return ["ERR ARG"] if tokens else engine.undo()
    if command == "STATE":
        return ["ERR ARG"] if tokens else engine.state()
    if command == "FILTER":
        if not registry.is_ready():
            return ["ERR STATE"]
        spec, error = search.parse_filter(tokens, lexer.split_pairs)
        if error:
            return ["ERR " + error]
        if not spec.validate_for(registry.config["players"]):
            return ["ERR RANGE"]
        return search.render_selection(search.select(registry.rolls, spec))
    if command == "STATS":
        if tokens:
            return ["ERR ARG"]
        if not registry.is_ready():
            return ["ERR STATE"]
        if registry.count() == 0:
            return ["ERR EMPTY"]
        return metrics.render_stats(registry.rolls, registry.config["players"])
    return ["ERR CMD"]


def run():
    """Read commands until QUIT, EXIT or EOF and return process status zero."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    while True:
        line = sys.stdin.readline()
        if not line:
            break
        parsed = lexer.tokenize(line)
        if parsed is None:
            continue
        command, tokens = parsed
        response = dispatch(engine, registry, command, tokens)
        if response is None:
            break
        emit(response)
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
