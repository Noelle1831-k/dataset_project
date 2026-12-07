"""Filter parsing, predicate evaluation, stable sorting, and top-K output."""

from domain import COLORS, MAX_WORDS, SORT_FIELDS, FlowError
from lexer import parse_int, parse_text, split_pair
from metrics import note_row, score_for, summarize

FILTER_KEYS = ("color", "priority", "min_words", "max_words", "linked",
               "title", "sort", "dir", "limit")


def parse_filter(args):
    """Validate FILTER options independently of note state."""
    options = {}
    for token in args:
        key, value = split_pair(token)
        if key not in FILTER_KEYS:
            raise FlowError("BAD_FIELD")
        if key in options:
            raise FlowError("BAD_FIELD")
        options[key] = value
    if "color" in options and options["color"] not in COLORS:
        raise FlowError("BAD_VALUE")
    if "priority" in options:
        parse_int(options["priority"], 1, 5)
    minimum = parse_int(options["min_words"], 0, MAX_WORDS) if "min_words" in options else 0
    maximum = parse_int(options["max_words"], 0, MAX_WORDS) if "max_words" in options else MAX_WORDS
    if minimum > maximum:
        raise FlowError("ARG")
    if "linked" in options and parse_int(options["linked"], 0, 1) not in (0, 1):
        raise FlowError("BAD_VALUE")
    if "title" in options:
        parse_text(options["title"])
    if "sort" in options and options["sort"] not in SORT_FIELDS:
        raise FlowError("BAD_VALUE")
    if "dir" in options and options["dir"] not in ("asc", "desc"):
        raise FlowError("BAD_VALUE")
    if "limit" in options:
        parse_int(options["limit"], 1, 100)
    return options


def matches(registry, note, options):
    """Apply all supplied predicates with short-circuit rejection."""
    if "color" in options and note.color != options["color"]:
        return False
    if "priority" in options and note.priority != int(options["priority"]):
        return False
    if "min_words" in options and note.words < int(options["min_words"]):
        return False
    if "max_words" in options and note.words > int(options["max_words"]):
        return False
    if "title" in options and note.title != options["title"]:
        return False
    if "linked" in options:
        linked = registry.linked(note.ident)
        if (options["linked"] == "1") != linked:
            return False
    return True


def primary_value(registry, row, field):
    """Extract a sortable value from a note/score row."""
    note, score, outgoing, incoming = row
    if field == "id":
        return note.ident
    if field == "title":
        return note.title
    if field == "words":
        return note.words
    if field == "priority":
        return note.priority
    if field == "score":
        return score
    if field == "out":
        return outgoing
    return incoming


def filter_notes(registry, args):
    """Render summary and rows for one FILTER command."""
    options = parse_filter(args)
    rows = []
    for note in registry.active_notes():
        if matches(registry, note, options):
            score, outgoing, incoming = score_for(registry, note)
            rows.append((note, score, outgoing, incoming))
    field = options.get("sort", "score")
    descending = options.get("dir", "desc") == "desc"
    rows.sort(key=lambda row: row[0].ident)
    rows.sort(key=lambda row: primary_value(registry, row, field), reverse=descending)
    scale = summarize([row[0] for row in rows])
    lines = ["RESULT count={} avg_words={} median_words={} p90_words={}".format(*scale)]
    maximum = int(options.get("limit", 100))
    for row in rows[:maximum]:
        lines.append(note_row(registry, row[0]))
    return lines
