"""Filtered scans, deterministic ordering, and top-K leaderboard queries."""
from domain import KINDS, SORTS, format_tags, note_score
from lexer import InputFault, allow, as_enum, as_int, as_token


def selector(args, key, default):
    """Decode an optional identifier selector, preserving the '*' wildcard."""
    raw = args.get(key, default)
    if raw == "*":
        return raw
    return as_token(args, key, default)


def matching(repo, book, kind, tag, minimum, maximum):
    """Collect notes satisfying every active scope predicate."""
    found = []
    for note in repo.notes.values():
        if book != "*" and note.book != book:
            continue
        if kind != "*" and note.kind != kind:
            continue
        if tag != "*" and tag not in note.tags:
            continue
        if note.words < minimum or note.words > maximum:
            continue
        found.append(note)
    return found


def order_notes(notes, sort_key):
    """Apply stable primary ordering with nid as the lexical tie-breaker."""
    if sort_key == "nid_asc":
        return sorted(notes, key=lambda n: n.nid)
    if sort_key == "words_asc":
        return sorted(notes, key=lambda n: (n.words, n.nid))
    if sort_key == "words_desc":
        return sorted(notes, key=lambda n: (-n.words, n.nid))
    return sorted(notes, key=lambda n: (-note_score(n), n.nid))


def render_note(note):
    """Canonical note row shared by filter output."""
    return (f"NOTE nid={note.nid} book={note.book} kind={note.kind} words={note.words} "
            f"tags={format_tags(note.tags)} bookmark={note.bookmark} highlight={note.highlight} "
            f"score={note_score(note)}")


def query_filter(repo, args):
    """Execute mode=filter and return response lines."""
    allow(args, "mode", "book", "kind", "tag", "minwords", "maxwords", "sort", "limit")
    book = selector(args, "book", "*")
    kind = as_enum(args, "kind", ("*",) + KINDS, "*")
    tag = selector(args, "tag", "*")
    minimum = as_int(args, "minwords", 0, 0, 250000)
    maximum = as_int(args, "maxwords", 250000, 0, 250000)
    if minimum > maximum:
        raise InputFault("RANGE")
    sort_key = as_enum(args, "sort", SORTS, "nid_asc")
    limit = as_int(args, "limit", 10, 0, 1000)
    if book != "*" and repo.find_book(book) is None:
        raise InputFault("NOT_FOUND")
    found = order_notes(matching(repo, book, kind, tag, minimum, maximum), sort_key)
    shown = found[:limit]
    lines = [f"RESULT mode=filter count={len(shown)} total={len(found)}"]
    lines.extend(render_note(note) for note in shown)
    return lines


def query_top(repo, args):
    """Execute mode=top, ranking by exact score then ascending nid."""
    allow(args, "mode", "book", "kind", "limit")
    book = selector(args, "book", "*")
    kind = as_enum(args, "kind", ("*",) + KINDS, "*")
    limit = as_int(args, "limit", 5, 0, 1000)
    if book != "*" and repo.find_book(book) is None:
        raise InputFault("NOT_FOUND")
    found = order_notes(matching(repo, book, kind, "*", 0, 250000), "score_desc")
    shown = found[:limit]
    lines = [f"RESULT mode=top count={len(shown)} total={len(found)}"]
    for index, note in enumerate(shown, 1):
        lines.append(f"RANK rank={index} nid={note.nid} book={note.book} "
                     f"score={note_score(note)} words={note.words}")
    return lines
