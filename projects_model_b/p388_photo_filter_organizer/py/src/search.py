"""Predicate filtering, range scanning and top-K leaderboard selection."""

from domain import check_rating, check_style

MAX_TOP_K = 100


def collect_predicates(fields):
    """Decode FILTER predicates into a normalized dictionary."""
    preds = {}
    if "category" in fields:
        value = fields["category"]
        preds["category"] = "" if value == "-" else value
    if "style" in fields:
        preds["style"] = check_style(fields["style"])
    if "tag" in fields:
        preds["tag"] = fields["tag"].lower()
    if "min_rating" in fields:
        preds["min_rating"] = check_rating(fields["min_rating"])
    if "max_rating" in fields:
        preds["max_rating"] = check_rating(fields["max_rating"])
    if preds.get("min_rating", 0) > preds.get("max_rating", 100):
        preds["empty"] = True
    return preds


def matches(record, preds):
    """Return True when a record satisfies every supplied predicate."""
    if preds.get("empty"):
        return False
    if "category" in preds and record.category_text() != preds["category"] and not (
        preds["category"] == "" and record.category_text() == "-"
    ):
        return False
    if "style" in preds and record.style != preds["style"]:
        return False
    if "tag" in preds and preds["tag"] not in record.tags:
        return False
    if "min_rating" in preds and record.rating < preds["min_rating"]:
        return False
    if "max_rating" in preds and record.rating > preds["max_rating"]:
        return False
    return True


def filter_rows(registry, preds):
    """Return matching records sorted by rating desc, uses desc, id asc."""
    found = [record for record in registry.values() if matches(record, preds)]
    found.sort(key=lambda rec: (-rec.rating, -rec.uses, rec.fid))
    return found


def apply_filter(registry, fields):
    """Render the FILTER command output block."""
    preds = collect_predicates(fields)
    rows = filter_rows(registry, preds)
    lines = ["OK FILTER %d" % len(rows)]
    for record in rows:
        lines.append(record.to_row())
    return lines


def apply_leaderboard(registry, fields):
    """Render top-K records ordered by uses desc, rating desc, id asc."""
    raw = fields.get("k", "")
    if not raw or not raw.isdigit():
        from lexer import LexError

        raise LexError("BAD_K")
    k = int(raw)
    if k < 1:
        from lexer import LexError

        raise LexError("BAD_K")
    k = min(k, MAX_TOP_K)
    style = check_style(fields["style"]) if "style" in fields else None
    pool = []
    for record in registry.values():
        if style is not None and record.style != style:
            continue
        pool.append(record)
    pool.sort(key=lambda rec: (-rec.uses, -rec.rating, rec.fid))
    picked = pool[:k]
    lines = ["OK LEADERBOARD %d" % len(picked)]
    rank = 1
    for record in picked:
        lines.append("%d %s %d %d" % (rank, record.fid, record.uses, record.rating))
        rank += 1
    return lines
