"""Command router and stdin -> stdout line protocol loop."""
import sys

import lexer
import metrics
import search
from journal import JournalLog
from ops import OperationEngine
from registry import Repository

STOP_COMMANDS = ("EXIT", "QUIT")


def filter_command(toks, registry):
    if len(toks) not in (7, 8):
        return ["ERR SYNTAX"]
    bounds, top, err = lexer.decode_window(toks[1:])
    if err is not None:
        return ["ERR " + err]
    hits = search.filter_tiles(registry, bounds, top)
    return metrics.format_filter(hits, registry.total_tiles())


def report_command(toks, registry):
    if len(toks) != 2:
        return ["ERR SYNTAX"]
    if not lexer.is_ident(toks[1]):
        return ["ERR ARG"]
    mosaic = registry.mosaic(toks[1])
    if mosaic is None:
        return ["ERR NO_MOSAIC"]
    return [metrics.format_report(metrics.compute_report(registry, mosaic))]


def route(toks, engine, registry):
    """Dispatch one token list; return (output lines, stop flag)."""
    cmd = toks[0]
    if cmd == "TILE":
        return engine.register_tile(toks), False
    if cmd == "MOSAIC":
        return engine.create_mosaic(toks), False
    if cmd == "PLACE":
        return engine.place_tile(toks), False
    if cmd == "CLEAR":
        return engine.clear_cell(toks), False
    if cmd == "FILTER":
        return filter_command(toks, registry), False
    if cmd == "REPORT":
        return report_command(toks, registry), False
    if cmd == "ROLLBACK":
        return engine.rollback(toks), False
    if cmd in STOP_COMMANDS:
        return [], True
    return ["ERR SYNTAX"], False


def run():
    """Read all stdin lines and emit canonical responses."""
    registry = Repository()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for line in sys.stdin:
        toks = lexer.tokenize(line)
        if not toks:
            continue
        lines, stop = route(toks, engine, registry)
        for out in lines:
            print(out)
        if stop:
            break
    return 0


def main():
    return run()


if __name__ == "__main__":
    sys.exit(main())
