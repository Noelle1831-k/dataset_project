"""Table-driven stdin/stdout command router for the chord engine."""

import sys

import domain
import metrics
import search
from journal import JournalLog
from lexer import CommandError, parse_beats, parse_filter, parse_id, parse_int, parse_quality, parse_root, tokenize
from ops import OperationEngine
from registry import Registry


def build_report_rows(registry):
    """Attach sequence-aware scores to registry chords."""
    rows = []
    previous = None
    for cid in registry.order:
        chord = registry.items[cid]
        rows.append((cid, domain.TENSION[chord.quality], chord.beats, chord.score(previous)))
        previous = chord.root
    return rows


def dispatch(tokens, registry, engine):
    """Route one token list, returning output lines and an exit flag."""
    command = tokens[0].upper()
    if command in ("EXIT", "QUIT"):
        if len(tokens) != 1:
            raise CommandError("ERR SYNTAX")
        return [], True
    if command == "DEFINE":
        if len(tokens) != 5:
            raise CommandError("ERR SYNTAX")
        cid = parse_id(tokens[1])
        root = parse_root(tokens[2])
        quality = parse_quality(tokens[3])
        beats = parse_beats(tokens[4])
        return engine.define(cid, root, quality, beats), False
    if command == "UPDATE":
        if len(tokens) != 4:
            raise CommandError("ERR SYNTAX")
        cid = parse_id(tokens[1])
        field = tokens[2].lower()
        return engine.update(cid, field, tokens[3]), False
    if command == "REMOVE":
        if len(tokens) != 2:
            raise CommandError("ERR SYNTAX")
        return engine.remove(parse_id(tokens[1])), False
    if command == "ROLLBACK":
        if len(tokens) != 2:
            raise CommandError("ERR SYNTAX")
        steps = parse_int(tokens[1], 1, 1000, "ERR BAD_VALUE")
        return engine.rollback(steps), False
    if command == "FILTER":
        return search.render(registry, parse_filter(tokens[1:])), False
    if command == "SUGGEST":
        if len(tokens) != 2:
            raise CommandError("ERR SYNTAX")
        return engine.suggest(parse_id(tokens[1])), False
    if command == "REPORT":
        if len(tokens) != 1:
            raise CommandError("ERR SYNTAX")
        return metrics.MetricsCalculator(build_report_rows(registry)).render(), False
    raise CommandError("ERR UNKNOWN_COMMAND")


def main():
    """Run the line protocol until EOF or an explicit exit command."""
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    for line in sys.stdin:
        tokens = tokenize(line)
        if not tokens:
            continue
        try:
            lines, stop = dispatch(tokens, registry, engine)
            for output in lines:
                print(output)
            if stop:
                return 0
        except CommandError as exc:
            print(exc.code)
        except Exception:
            print("ERR SYNTAX")
    return 0


if __name__ == "__main__":
    sys.exit(main())
