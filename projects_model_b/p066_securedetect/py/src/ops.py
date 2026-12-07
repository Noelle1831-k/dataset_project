"""Stateful threat operations and command policy routing."""
from lexer import LexError, check_args, parse_id, parse_int
from domain import build_threat, canonical_row
import journal
import search
import metrics

REGISTER_KEYS = ("id", "category", "severity", "confidence", "source", "status")


def cmd_register(reg, log, args):
    """Create a threat and emit its initial risk assessment."""
    check_args(args, set(REGISTER_KEYS), REGISTER_KEYS[:-1])
    threat = build_threat(args)
    if threat.ident in reg.records:
        raise LexError("DUPLICATE")
    log.record(reg)
    reg.add(threat)
    return ["OK REGISTER id={} score={} alert={}".format(
        threat.ident, threat.score, 1 if threat.alert else 0)]


def cmd_update(reg, log, args):
    """Update one field transactionally and report the new score."""
    check_args(args, {"id", "field", "value"}, ("id", "field", "value"))
    ident = parse_id(args["id"])
    field = args["field"].lower()
    old = reg.get(ident)
    updated = old.with_update(field, args["value"])
    log.record(reg)
    reg.replace(updated)
    return ["OK UPDATE id={} field={} score={}".format(ident, field, updated.score)]


def cmd_remove(reg, log, args):
    """Remove a threat while preserving one undo snapshot."""
    check_args(args, {"id"}, ("id",))
    ident = parse_id(args["id"])
    reg.get(ident)
    log.record(reg)
    reg.remove(ident)
    return ["OK REMOVE id={} revision={}".format(ident, reg.revision)]


def cmd_inspect(reg, _log, args):
    """Render a single canonical record."""
    check_args(args, {"id"}, ("id",))
    threat = reg.get(parse_id(args["id"]))
    return ["RECORD {} revision={}".format(canonical_row(threat), reg.revision)]


def cmd_filter(reg, _log, args):
    """Apply conjunctive predicates and emit count plus sorted rows."""
    rows = search.apply_filter(reg, args)
    lines = ["COUNT {}".format(len(rows))]
    lines.extend("ROW " + canonical_row(threat) for threat in rows)
    return lines


def cmd_leaderboard(reg, _log, args):
    """Emit a deterministic top-K risk ranking."""
    ranked, limit = search.leaderboard(reg, args)
    lines = ["LEADERBOARD {}".format(limit)]
    for position, threat in enumerate(ranked, 1):
        lines.append("RANK {} id={} score={}".format(position, threat.ident, threat.score))
    return lines


def cmd_report(reg, _log, _args):
    """Emit one aggregate security posture line."""
    return [metrics.render_report(reg)]


def cmd_rollback(reg, log, args):
    """Restore a snapshot chain prefix and report the resulting revision."""
    check_args(args, {"steps"}, ("steps",))
    steps = parse_int(args["steps"], 0, 1000)
    restored = log.rollback(reg, steps)
    return ["OK ROLLBACK restored={} revision={}".format(restored, reg.revision)]


HANDLERS = {
    "REGISTER": cmd_register,
    "UPDATE": cmd_update,
    "REMOVE": cmd_remove,
    "INSPECT": cmd_inspect,
    "FILTER": cmd_filter,
    "LEADERBOARD": cmd_leaderboard,
    "REPORT": cmd_report,
    "ROLLBACK": cmd_rollback,
}


def dispatch(reg, log, command, args):
    """Route one command or raise an unknown-command protocol error."""
    handler = HANDLERS.get(command)
    if handler is None:
        raise LexError("SYNTAX")
    return handler(reg, log, args)
