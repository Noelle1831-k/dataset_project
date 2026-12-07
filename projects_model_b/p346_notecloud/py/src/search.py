"""Predicate filtering, multi-key ordering and top-K selection."""

from lexer import ProtocolError, int_param, reject_unknown, decode_int
from domain import SORT_KEYS, TAG_RE, WORDS_MAX, check_words

FILTER_KEYS = ("nb", "tag", "minw", "maxw", "pinned", "sort", "top")


def check_tag(value):
    """Validate a single filter tag token."""
    if TAG_RE.match(value) is None:
        raise ProtocolError("VALUE")
    return value


def collect(reg, nb_id, tag, minw, maxw, pinned):
    """Scan one notebook and keep notes satisfying every predicate."""
    kept = []
    for note in reg.notes_in(nb_id):
        if tag is not None and not note.has_tag(tag):
            continue
        if note.words < minw or note.words > maxw:
            continue
        if pinned >= 0 and note.pinned != pinned:
            continue
        kept.append(note)
    return kept


def order_notes(notes, mode):
    """Apply the deterministic multi-key ordering for the requested mode."""
    if mode == "id":
        return sorted(notes, key=lambda item: item.id)
    if mode == "title":
        return sorted(notes, key=lambda item: (item.title, item.id))
    return sorted(notes, key=lambda item: (-item.words, item.title, item.id))


def evaluate(reg, params):
    """Validate FILTER arguments and render the ranked result rows."""
    reject_unknown(params, FILTER_KEYS)
    if "nb" not in params:
        raise ProtocolError("ARGS")
    nb_id = decode_int(params["nb"])
    minw = int_param(params, "minw", FILTER_KEYS, default=0)
    maxw = int_param(params, "maxw", FILTER_KEYS, default=WORDS_MAX)
    pinned = int_param(params, "pinned", FILTER_KEYS, default=-1)
    top = int_param(params, "top", FILTER_KEYS, default=0)
    sort = params.get("sort", "words")
    if reg.notebook(nb_id) is None:
        raise ProtocolError("NO_NB")
    tag = check_tag(params["tag"]) if "tag" in params else None
    if sort not in SORT_KEYS:
        raise ProtocolError("VALUE")
    check_words(minw)
    check_words(maxw)
    if minw > maxw:
        raise ProtocolError("ARGS")
    if pinned < -1 or pinned > 1:
        raise ProtocolError("VALUE")
    if top < 0 or top > 200:
        raise ProtocolError("VALUE")
    rows = order_notes(collect(reg, nb_id, tag, minw, maxw, pinned), sort)
    if top > 0:
        rows = rows[:top]
    lines = ["OK FILTER %d" % len(rows)]
    for note in rows:
        lines.append(note.row())
    return lines
