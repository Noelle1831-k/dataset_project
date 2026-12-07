"""stdin/stdout command router for the Secret Note Keeper engine."""

import sys

import domain
import lexer
import metrics
import search
from journal import JournalLog
from ops import BAD_ERR, OperationEngine
from registry import Registry

STOP_WORDS = ("EXIT", "QUIT")


def dispatch(engine, command, args):
    """Route one parsed command and return printable lines plus stop flag."""
    registry = engine.registry
    if command == "ADD":
        _, lines = engine.add(args)
        return lines, False
    if command == "EDIT":
        _, lines = engine.edit(args)
        return lines, False
    if command == "DELETE":
        _, lines = engine.delete(args)
        return lines, False
    if command == "UNDO":
        _, lines = engine.undo(args)
        return lines, False
    if command == "SHOW":
        try:
            note_id = lexer.decode_int(args[0])
        except lexer.LexError:
            return [BAD_ERR], False
        note = registry.get(note_id)
        if note is None:
            return ["ERR NOT_FOUND"], False
        return [metrics.render_note(note)], False
    if command == "FIND":
        return handle_find(registry, args), False
    if command == "REPORT":
        return handle_report(registry, args), False
    return [BAD_ERR], False


def _valid_notebook(token):
    """A selector is either '*' or a bounded ordinary token."""
    return token == "*" or lexer.token_ok(token, domain.MAX_NOTEBOOK)


def handle_find(registry, args):
    """Validate FIND selectors and render filtered, ordered results."""
    notebook, minimum, order, limit = args
    try:
        min_priority = lexer.decode_int(minimum)
        max_rows = lexer.decode_int(limit)
    except lexer.LexError:
        return [BAD_ERR]
    if not _valid_notebook(notebook) or order not in domain.SORTS:
        return [BAD_ERR]
    if not domain.MIN_PRIORITY <= min_priority <= domain.MAX_PRIORITY:
        return ["ERR RANGE"]
    if not 1 <= max_rows <= 100:
        return ["ERR RANGE"]
    matches = search.filter_notes(registry.all_notes(), notebook, min_priority)
    ordered = search.sort_notes(matches, order)[:max_rows]
    if not ordered:
        return ["NONE"]
    lines = [metrics.render_list_note(note) for note in ordered]
    lines.append(f"COUNT n={len(ordered)}")
    return lines


def handle_report(registry, args):
    """Render all-notebook or per-notebook statistics and ranking rows."""
    notebook, limit_token = args
    try:
        limit = lexer.decode_int(limit_token)
    except lexer.LexError:
        return [BAD_ERR]
    if not _valid_notebook(notebook):
        return [BAD_ERR]
    if not 1 <= limit <= 100:
        return ["ERR RANGE"]
    matches = search.filter_notes(registry.all_notes(), notebook, 0)
    shown = search.rank_notes(matches, limit)
    return metrics.build_report(matches, shown)


def run(lines):
    """Process an iterable of raw lines; keep errors isolated to each command."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    output = []
    for raw in lines:
        try:
            parts = lexer.tokenize(raw)
        except lexer.LexError:
            output.append(BAD_ERR)
            continue
        if not parts:
            continue
        if parts[0] in STOP_WORDS:
            if len(parts) != 1:
                output.append(BAD_ERR)
                continue
            break
        try:
            command, args = lexer.parse_command(raw)
        except lexer.LexError:
            output.append(BAD_ERR)
            continue
        lines_out, stop = dispatch(engine, command, args)
        output.extend(lines_out)
        if stop:
            break
    return output


def main():
    """Read all stdin lines and emit one deterministic output stream."""
    result = run(sys.stdin.read().splitlines())
    if result:
        sys.stdout.write("\n".join(result) + "\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
