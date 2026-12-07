"""Predicate filtering, deterministic ordering and top-K ranking."""
import domain
import lexer

FILTER_KEYS = {"lang", "status", "topic", "tag", "min_score", "max_score",
               "sort", "order", "limit"}
SORT_FIELDS = ("id", "title", "score", "rev")
ORDERS = ("asc", "desc")


def _matches(note, fields):
    """Apply conjunctive equality and inclusive score predicates."""
    if "lang" in fields and note.lang != fields["lang"]:
        return False
    if "status" in fields and note.status != fields["status"]:
        return False
    if "topic" in fields and note.topic != fields["topic"]:
        return False
    if "tag" in fields and note.tag != fields["tag"]:
        return False
    return True


def _ordered(notes, sort_key, order):
    """Sort by id first, then primary key, preserving ascending id ties."""
    base = sorted(notes, key=lambda note: note.note_id)
    if sort_key == "title":
        primary = lambda note: note.title
    elif sort_key == "score":
        primary = lambda note: note.score
    elif sort_key == "rev":
        primary = lambda note: note.rev
    else:
        primary = lambda note: note.note_id
    return sorted(base, key=primary, reverse=(order == "desc"))


def apply_filter(registry, fields):
    """Validate filters and render a bounded canonical result set."""
    if not lexer.check_keys(fields, FILTER_KEYS):
        return {"ok": False, "code": "ARG"}
    for key in ("lang", "status", "topic", "tag"):
        if key in fields:
            read = lexer.text_field(fields, key)
            if not read["ok"]:
                return read
    if "lang" in fields and not domain.is_lang(fields["lang"]):
        return {"ok": False, "code": "ARG"}
    if "status" in fields and not domain.is_status(fields["status"]):
        return {"ok": False, "code": "ARG"}
    low = lexer.int_field(fields, "min_score", 0, 100, required=False, default=0)
    high = lexer.int_field(fields, "max_score", 0, 100, required=False, default=100)
    limit = lexer.int_field(fields, "limit", 1, 100, required=False, default=100)
    for result in (low, high, limit):
        if not result["ok"]:
            return result
    if low["value"] > high["value"]:
        return {"ok": False, "code": "RANGE"}
    sort_key = fields.get("sort", "score")
    order = fields.get("order", "desc")
    if sort_key not in SORT_FIELDS or order not in ORDERS:
        return {"ok": False, "code": "ARG"}
    selected = [note for note in registry.all_notes()
                if _matches(note, fields)
                and low["value"] <= note.score <= high["value"]]
    total = len(selected)
    selected = _ordered(selected, sort_key, order)[:limit["value"]]
    lines = [f"RESULT count={len(selected)} total={total}"]
    lines.extend(domain.note_line(note) for note in selected)
    return {"ok": True, "lines": lines}


def leaderboard(registry, fields):
    """Rank notes by score descending with a stable ascending-id tie-break."""
    allowed = {"n", "lang", "topic", "status"}
    if not lexer.check_keys(fields, allowed):
        return {"ok": False, "code": "ARG"}
    count = lexer.int_field(fields, "n", 1, 20, required=False, default=5)
    if not count["ok"]:
        return count
    for key in ("lang", "status", "topic"):
        if key in fields:
            read = lexer.text_field(fields, key)
            if not read["ok"]:
                return read
    if "lang" in fields and not domain.is_lang(fields["lang"]):
        return {"ok": False, "code": "ARG"}
    if "status" in fields and not domain.is_status(fields["status"]):
        return {"ok": False, "code": "ARG"}
    selected = [note for note in registry.all_notes() if _matches(note, fields)]
    selected = _ordered(selected, "score", "desc")
    lines = [f"RANK pos={pos} id={note.note_id} score={note.score} "
             f"title={note.title} lang={note.lang}"
             for pos, note in enumerate(selected[:count["value"]], 1)]
    lines.append(f"TOTAL n={len(selected)}")
    return {"ok": True, "lines": lines}
