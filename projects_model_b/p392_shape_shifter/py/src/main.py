"""Shape Shifter stdin-to-stdout command router and game loop."""

import sys

from domain import DomainError
from journal import JournalError
from lexer import LexError, check_keys, decode_pattern, parse_int, parse_pairs, parse_shape, split_line
from metrics import evaluate, render_list, render_score
from ops import OperationEngine
from search import filter_records, scan_records, sort_records, top_k


def run_init(engine, tokens):
    """Parse INIT and build a clean board."""
    pairs = parse_pairs(tokens)
    check_keys(pairs, ("rows", "cols", "pattern"))
    rows = parse_int(pairs["rows"], 1, 6)
    cols = parse_int(pairs["cols"], 1, 6)
    cells = decode_pattern(pairs["pattern"], rows, cols)
    puzzle = engine.init(rows, cols, cells)
    return ["OK INIT rows={} cols={} slots={}".format(rows, cols, puzzle.slots)]


def run_place(engine, tokens):
    """Parse PLACE and register a new piece."""
    pairs = parse_pairs(tokens)
    check_keys(pairs, ("id", "shape", "x", "y", "rot"))
    piece = engine.place(
        pairs["id"], parse_shape(pairs["shape"]),
        parse_int(pairs["x"], 0, 5), parse_int(pairs["y"], 0, 5),
        parse_int(pairs["rot"], 0, 3)
    )
    return ["OK PLACE id={} pieces={}".format(piece.id, engine.registry.size())]


def run_shift(engine, tokens):
    """Parse SHIFT and move one existing piece."""
    pairs = parse_pairs(tokens)
    check_keys(pairs, ("id", "x", "y", "rot"))
    piece = engine.shift(
        pairs["id"], parse_int(pairs["x"], 0, 5),
        parse_int(pairs["y"], 0, 5), parse_int(pairs["rot"], 0, 3)
    )
    return ["OK SHIFT id={} x={} y={} rot={}".format(piece.id, piece.x, piece.y, piece.rot)]


def run_remove(engine, tokens):
    """Parse REMOVE and delete one piece."""
    pairs = parse_pairs(tokens)
    check_keys(pairs, ("id",))
    piece = engine.remove(pairs["id"])
    return ["OK REMOVE id={} pieces={}".format(piece.id, engine.registry.size())]


def run_undo(engine, tokens):
    """Parse UNDO with an optional bounded step count."""
    pairs = parse_pairs(tokens)
    check_keys(pairs, (), ("n",))
    steps = parse_int(pairs["n"], 1, 32) if "n" in pairs else 1
    engine.undo(steps)
    return ["OK UNDO restored={} pieces={}".format(steps, engine.registry.size())]


def run_score(engine, tokens):
    """Evaluate board fit and append a policy alert."""
    pairs = parse_pairs(tokens)
    check_keys(pairs, ())
    engine.require_board()
    records = scan_records(engine.registry, engine.puzzle)
    summary = evaluate(records, engine.registry.size(), engine.puzzle.slots)
    return [render_score(summary, engine.alert(summary["fit_bp"]))]


def run_list(engine, tokens):
    """Filter, order, limit and format piece rows."""
    pairs = parse_pairs(tokens)
    check_keys(pairs, (), ("shape", "status", "sort", "limit"))
    engine.require_board()
    shape = parse_shape(pairs["shape"]) if "shape" in pairs else None
    status = pairs["status"].lower() if "status" in pairs else None
    if status is not None and status.upper() not in ("EXACT", "PARTIAL", "MISMATCH", "OFF"):
        raise LexError("STATUS")
    mode = pairs["sort"].lower() if "sort" in pairs else "id"
    if mode not in ("id", "fit", "x", "y"):
        raise LexError("SORT")
    limit = parse_int(pairs["limit"], 1, 64) if "limit" in pairs else None
    records = scan_records(engine.registry, engine.puzzle)
    matched = filter_records(records, shape, status)
    ordered = sort_records(matched, mode)
    visible = top_k(ordered, limit)
    return render_list(visible, len(matched))


def dispatch(engine, command, tokens):
    """Route one parsed command and return (lines, should_stop)."""
    if command == "INIT":
        return run_init(engine, tokens), False
    if command == "PLACE":
        return run_place(engine, tokens), False
    if command == "SHIFT":
        return run_shift(engine, tokens), False
    if command == "REMOVE":
        return run_remove(engine, tokens), False
    if command == "UNDO":
        return run_undo(engine, tokens), False
    if command == "SCORE":
        return run_score(engine, tokens), False
    if command == "LIST":
        return run_list(engine, tokens), False
    if command in ("EXIT", "QUIT"):
        if tokens:
            raise LexError("ARG")
        return [], True
    raise LexError("COMMAND")


def main():
    """Run the line protocol until EOF or an explicit exit command."""
    engine = OperationEngine()
    for raw in sys.stdin:
        command, tokens = split_line(raw)
        if not command:
            continue
        try:
            lines, stop = dispatch(engine, command, tokens)
            for line in lines:
                print(line)
            if stop:
                break
        except (LexError, DomainError, JournalError) as err:
            print("ERR {}".format(err.code))
        except Exception:
            print("ERR INTERNAL")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
