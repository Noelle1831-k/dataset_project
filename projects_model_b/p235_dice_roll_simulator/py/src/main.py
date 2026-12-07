"""Command router and stdin -> stdout loop for the deterministic dice table."""
import sys
from domain import REPORT_K
from lexer import collect, reject_keys, tokenize
from metrics import compute_stats, format_stats
from ops import OperationEngine
from search import filter_by_sum, leaderboard

REPORT_SPEC = {"k": REPORT_K, "min": (0, 10000)}

def dispatch(engine, command):
    """Route one parsed command; returns (output_lines, should_stop)."""
    cmd = command["cmd"]
    args = command["args"]
    if cmd in ("EXIT", "QUIT"):
        if args:
            return ["ERR ARG"], False
        return ["BYE"], True
    if cmd == "INIT":
        error, lines = engine.init(args)
    elif cmd == "ROLL":
        error, lines = engine.roll(args)
    elif cmd == "EVAL":
        error, lines = engine.evaluate(args)
    elif cmd == "UNDO":
        error, lines = engine.undo(args)
    elif cmd == "STATS":
        return render_stats(engine, args), False
    elif cmd == "REPORT":
        return render_report(engine, args), False
    else:
        return ["ERR SYNTAX"], False
    return ([error] if error is not None else lines), False

def render_stats(engine, args):
    """Validate STATS context and format the aggregate line."""
    if not engine.ready:
        return ["ERR STATE"]
    error = reject_keys(args, ())
    if error is not None:
        return [error]
    if engine.registry.size() == 0:
        return ["ERR EMPTY"]
    return [format_stats(compute_stats(engine.registry.sums()))]

def render_report(engine, args):
    """Validate REPORT filters and render the ranked leaderboard."""
    if not engine.ready:
        return ["ERR STATE"]
    values, error = collect(args, REPORT_SPEC, {"k": 3, "min": 0})
    if error is not None:
        return [error]
    records = filter_by_sum(engine.registry.all_rolls(), values["min"], 10000)
    if not records:
        return ["ERR EMPTY"]
    return leaderboard(records, values["k"])

def main():
    """Read commands until EOF or an explicit exit command."""
    engine = OperationEngine()
    for raw in sys.stdin.read().splitlines():
        if not raw.strip():
            continue
        command, error = tokenize(raw)
        if error is not None:
            print(error)
            continue
        lines, stop = dispatch(engine, command)
        for line in lines:
            print(line)
        if stop:
            break
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
