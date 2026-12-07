"""Command router and stdin->stdout protocol loop."""

import sys

from domain import MAX_LINES, MAX_PRIORITY, MIN_PRIORITY
from lexer import (
    LexError,
    parse_command,
    parse_ident,
    parse_int,
    parse_pairs,
    require_keys,
    tokenize,
)
from metrics import compute_score, format_detail
from ops import OperationEngine
from search import resolve_status, run_filter

ALLOWED = {
    "CREATE": ("id", "owner", "lines", "priority"),
    "REVIEW": ("id", "lines"),
    "CONFLICT": ("id", "delta"),
    "MERGE": ("id",),
    "REPORT": ("id",),
    "FILTER": ("min_score", "status", "top"),
    "ROLLBACK": ("steps",),
}


def handle_create(engine, pairs):
    """Decode CREATE fields and emit the creation acknowledgement."""
    fields = require_keys(pairs, ALLOWED["CREATE"])
    eid = parse_ident(fields["id"])
    owner = parse_ident(fields["owner"], max_len=12)
    lines = parse_int(fields["lines"], 0, MAX_LINES)
    priority = parse_int(fields["priority"], MIN_PRIORITY, MAX_PRIORITY)
    workspace = engine.create(eid, owner, lines, priority)
    return ["OK CREATE id=%s rev=%d status=%s score=%d"
            % (workspace.eid, workspace.rev, workspace.status,
               compute_score(workspace))]


def handle_review(engine, pairs):
    """Decode REVIEW fields and report the new coverage."""
    fields = require_keys(pairs, ALLOWED["REVIEW"])
    eid = parse_ident(fields["id"])
    amount = parse_int(fields["lines"], 1, MAX_LINES)
    workspace = engine.review(eid, amount)
    return ["OK REVIEW id=%s reviewed=%d coverage_bp=%d score=%d"
            % (workspace.eid, workspace.reviewed, workspace.coverage_bp(),
               compute_score(workspace))]


def handle_conflict(engine, pairs):
    """Decode CONFLICT fields; delta must be a non-zero small step."""
    fields = require_keys(pairs, ALLOWED["CONFLICT"])
    eid = parse_ident(fields["id"])
    delta = parse_int(fields["delta"], -10, 10)
    if delta == 0:
        raise LexError("ARG")
    workspace = engine.conflict(eid, delta)
    return ["OK CONFLICT id=%s conflicts=%d score=%d"
            % (workspace.eid, workspace.conflicts, compute_score(workspace))]


def handle_merge(engine, pairs):
    """Decode MERGE and surface the policy-gated transition."""
    fields = require_keys(pairs, ALLOWED["MERGE"])
    eid = parse_ident(fields["id"])
    workspace = engine.merge(eid)
    return ["OK MERGE id=%s rev=%d status=%s score=%d"
            % (workspace.eid, workspace.rev, workspace.status,
               compute_score(workspace))]


def handle_report(engine, pairs):
    """Decode REPORT and render the full workspace detail line."""
    fields = require_keys(pairs, ALLOWED["REPORT"])
    eid = parse_ident(fields["id"])
    return [format_detail(engine.lookup(eid))]


def handle_filter(engine, pairs):
    """Decode FILTER options and delegate to the ranking scan."""
    require_keys(pairs, ("min_score",))
    min_score = parse_int(pairs["min_score"], 0, 100)
    status_filter = None
    if "status" in pairs:
        status_filter = resolve_status(pairs["status"])
    limit = None
    if "top" in pairs:
        limit = parse_int(pairs["top"], 1, 200)
    return run_filter(engine.registry, min_score, status_filter, limit)


def handle_rollback(engine, pairs):
    """Decode ROLLBACK and undo the requested number of mutations."""
    fields = require_keys(pairs, ALLOWED["ROLLBACK"])
    steps = parse_int(fields["steps"], 1, 20000)
    restored = engine.rollback(steps)
    return ["OK ROLLBACK steps=%d remaining=%d"
            % (restored, engine.journal.size())]


HANDLERS = {
    "CREATE": handle_create,
    "REVIEW": handle_review,
    "CONFLICT": handle_conflict,
    "MERGE": handle_merge,
    "REPORT": handle_report,
    "FILTER": handle_filter,
    "ROLLBACK": handle_rollback,
}


def dispatch(engine, command, tokens):
    """Route one decoded command to its handler module function."""
    handler = HANDLERS.get(command)
    if handler is None:
        raise LexError("UNKNOWN")
    pairs = parse_pairs(tokens, ALLOWED[command])
    return handler(engine, pairs)


def main():
    """Consume protocol lines until EXIT, QUIT or end of input."""
    engine = OperationEngine()
    while True:
        raw = sys.stdin.readline()
        if raw == "":
            break
        text = raw.strip()
        if not text:
            continue
        try:
            tokens = tokenize(text)
            command = parse_command(tokens)
            if command in ("EXIT", "QUIT"):
                print("BYE")
                return 0
            for line in dispatch(engine, command, tokens[1:]):
                print(line)
        except LexError as exc:
            print("ERR %s" % exc.code)
    return 0


if __name__ == "__main__":
    sys.exit(main())
