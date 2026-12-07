"""Operand resolution, history windowing and line formatting helpers."""

from parser import is_name, parse_int


def classify(tok):
    """Token class: NUM for literals, NAME for identifiers, OTHER junk."""
    ok, _ = parse_int(tok)
    if ok:
        return "NUM"
    if is_name(tok):
        return "NAME"
    return "OTHER"


def resolve_operand(store, tok):
    """Resolve a literal or a live variable. Returns (status, value)."""
    kind = classify(tok)
    if kind == "NUM":
        return ("OK", parse_int(tok)[1])
    if kind == "NAME":
        if not store.has(tok):
            return ("NOENT", 0)
        return ("OK", store.get(tok))
    return ("BADARG", 0)


def history_window(hist, limit):
    """Collect the newest `limit` entries, oldest first."""
    entries = hist.tail(limit)
    if not entries:
        return []
    return entries


def entry_line(entry):
    """Render one history record as `#seq detail`."""
    return "#" + str(entry["seq"]) + " " + entry["text"]


def describe(entries):
    """Render a batch of history records, honouring short-circuit skips."""
    lines = []
    for entry in entries:
        text = entry["text"]
        if len(text) == 0:
            continue
        lines.append(entry_line(entry))
    return lines
