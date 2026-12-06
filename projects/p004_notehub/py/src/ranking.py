"""Deterministic top-K ranking with multi-key tie-breaking."""

from parser import parse_int, parse_lang
from query import select_notes


def validate_top(parts):
    if len(parts) != 3:
        return None, "ARGS"
    limit, err1 = parse_int(parts[1], 1, 100)
    lang, err2 = parse_lang(parts[2], True)
    if err1 or err2:
        return None, "VALUE"
    return (limit, lang), None


def rank_notes(notes, limit):
    ordered = sorted(notes, key=lambda note: (-note.score, -note.lines, note.id))
    return ordered[:limit]


def render_top(store, parts):
    spec, err = validate_top(parts)
    if err:
        return f"ERR {err}"
    limit, lang = spec
    candidates = select_notes(store, lang, "*", 0, 100)
    chosen = rank_notes(candidates, limit)
    lines = [f"TOP {limit}"]
    position = 1
    for note in chosen:
        lines.append(f"RANK {position} {note.id} {note.score} {note.lines}")
        position += 1
    lines.append(f"END {len(chosen)}")
    return "\n".join(lines)
