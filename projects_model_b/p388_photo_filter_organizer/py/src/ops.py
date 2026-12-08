"""Stateful domain operations, policy rules and alert triggers."""

from domain import (
    Filter,
    build_filter,
    check_category,
    check_rating,
    check_style,
    check_tags,
    check_uses,
)
from lexer import LexError
from registry import clone

MUTABLE_KEYS = ("rating", "style", "category", "tags", "uses")
LOW_RATING = 60
HOT_USES = 500


def apply_register(registry, journal, fields):
    """Register a new filter, journaling nothing since no prior state exists."""
    record = build_filter(fields)
    if registry.has(record.fid):
        raise LexError("DUP_ID")
    registry.insert(record)
    return ["OK REGISTERED %s %s %d" % (record.fid, record.style, record.rating)]


def apply_update(registry, journal, fields):
    """Mutate selected fields of an existing filter with a pre-image snapshot."""
    fid = fields.get("id", "")
    record = registry.get(fid)
    if record is None:
        raise LexError("NOT_FOUND")
    present = [key for key in MUTABLE_KEYS if key in fields]
    if not present:
        raise LexError("NO_FIELDS")
    draft = Filter(
        record.fid,
        record.name,
        record.category,
        record.style,
        record.rating,
        list(record.tags),
        record.uses,
    )
    if "rating" in fields:
        draft.rating = check_rating(fields["rating"])
    if "style" in fields:
        draft.style = check_style(fields["style"])
    if "category" in fields:
        draft.category = check_category(fields["category"])
    if "tags" in fields:
        draft.tags = check_tags(fields["tags"])
    if "uses" in fields:
        draft.uses = check_uses(fields["uses"])
    journal.record(record.fid, record)
    registry.replace(draft)
    return ["OK UPDATED %s %d %d" % (draft.fid, draft.rating, draft.uses)]


def apply_remove(registry, journal, fields):
    """Remove a filter, journaling its pre-image for later rollback."""
    fid = fields.get("id", "")
    record = registry.get(fid)
    if record is None:
        raise LexError("NOT_FOUND")
    journal.record(record.fid, record)
    registry.delete(record.fid)
    return ["OK REMOVED %s %d" % (record.fid, registry.size())]


def apply_rollback(registry, journal, fields):
    """Replay the journal backwards by a bounded number of steps."""
    raw = fields.get("steps", "")
    try:
        steps = int(raw)
    except (TypeError, ValueError):
        raise LexError("BAD_STEPS")
    if steps < 0 or steps > 100000:
        raise LexError("BAD_STEPS")
    applied = journal.replay(registry, steps)
    return ["OK ROLLED_BACK %d %d" % (applied, journal.depth())]


def alert_lines(registry):
    """Emit policy alert lines for low rated or hot filters."""
    cold = []
    hot = []
    for record in registry.values():
        if record.rating < LOW_RATING:
            cold.append(record)
        elif record.uses >= HOT_USES:
            hot.append(record)
    cold.sort(key=lambda rec: (rec.rating, rec.fid))
    hot.sort(key=lambda rec: (-rec.uses, rec.fid))
    lines = []
    for record in cold:
        lines.append("ALERT COLD %s %d" % (record.fid, record.rating))
    for record in hot:
        lines.append("ALERT HOT %s %d" % (record.fid, record.uses))
    return lines


def snapshot_pair(record):
    """Return an immutable (id, rating) pair used by report generators."""
    return (record.fid, clone(record).rating)
