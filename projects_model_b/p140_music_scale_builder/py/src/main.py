"""Table-driven stdin/stdout command router for the scale builder."""
import sys

from domain import CODE_BAD_ARGS, CODE_BAD_VALUE, CODE_NOT_FOUND, PITCH_MAX, PITCH_MIN
from journal import JournalLog
from lexer import bounded, require_keys, split_fields, tokenize_line, valid_token
from metrics import inspect_line, report_line
from ops import OperationEngine
from registry import Registry
from search import filter_pitches, format_pitches, leaderboard_lines


def run_filter(registry, tokens):
    """Apply an inclusive pitch-range query with default-open bounds."""
    fields, _ = split_fields(tokens)
    if not require_keys(fields, (), ("id", "min", "max")):
        return ["ERR " + CODE_BAD_ARGS]
    sid = fields.get("id")
    if not valid_token(sid, 16):
        return ["ERR " + CODE_BAD_VALUE]
    low = bounded(fields.get("min", "0"), PITCH_MIN, PITCH_MAX)
    high = bounded(fields.get("max", "127"), PITCH_MIN, PITCH_MAX)
    if low is None or high is None or low > high:
        return ["ERR " + CODE_BAD_VALUE]
    scale = registry.get(sid)
    if scale is None:
        return ["ERR " + CODE_NOT_FOUND + " id=" + sid]
    hits = filter_pitches(scale, low, high)
    return ["FILTER id=" + sid + " count=" + str(len(hits)) + " pitches=" + format_pitches(hits)]


def run_report(registry, tokens):
    """Emit a rollup only for a live, non-empty scale."""
    fields, _ = split_fields(tokens)
    if not require_keys(fields, ("id",)):
        return ["ERR " + CODE_BAD_ARGS]
    sid = fields["id"]
    if not valid_token(sid, 16):
        return ["ERR " + CODE_BAD_VALUE]
    scale = registry.get(sid)
    if scale is None:
        return ["ERR " + CODE_NOT_FOUND + " id=" + sid]
    if not scale.pitches:
        return ["ERR EMPTY id=" + sid]
    return [report_line(scale)]


def run_leaderboard(registry, tokens):
    """Rank registered scales, optionally limiting the displayed prefix."""
    fields, _ = split_fields(tokens)
    if not require_keys(fields, (), ("limit",)):
        return ["ERR " + CODE_BAD_ARGS]
    limit = bounded(fields.get("limit", "5"), 1, 50)
    if limit is None:
        return ["ERR " + CODE_BAD_VALUE]
    return leaderboard_lines(registry.values(), limit)


def run_inspect(registry, tokens):
    """Render one scale without mutating any state."""
    fields, _ = split_fields(tokens)
    if not require_keys(fields, ("id",)):
        return ["ERR " + CODE_BAD_ARGS]
    sid = fields["id"]
    if not valid_token(sid, 16):
        return ["ERR " + CODE_BAD_VALUE]
    scale = registry.get(sid)
    if scale is None:
        return ["ERR " + CODE_NOT_FOUND + " id=" + sid]
    return [inspect_line(scale)]


def dispatch(engine, command, tokens):
    """Route a parsed command and return output lines plus a stop flag."""
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "DEFINE":
        return [engine.define(tokens)], False
    if command == "ADD":
        return [engine.add(tokens)], False
    if command == "REMOVE":
        return [engine.remove(tokens)], False
    if command == "ROLLBACK":
        return [engine.rollback(tokens)], False
    if command == "FILTER":
        return run_filter(engine.registry, tokens), False
    if command == "REPORT":
        return run_report(engine.registry, tokens), False
    if command == "LEADERBOARD":
        return run_leaderboard(engine.registry, tokens), False
    if command == "INSPECT":
        return run_inspect(engine.registry, tokens), False
    return ["ERR BAD_COMMAND cmd=" + command.lower()], False


def run(stream):
    """Consume stdin lines until EOF or an explicit termination command."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in stream:
        tokens = tokenize_line(raw)
        if not tokens:
            continue
        command = tokens[0].upper()
        lines, stop = dispatch(engine, command, tokens[1:])
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
