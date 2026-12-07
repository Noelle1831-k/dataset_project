"""Predicate filtering, multi-key ordering, and bounded search output."""
from lexer import CommandError, parse_int, validate_id, within


def no_unknown(args, allowed):
    if set(args) - allowed:
        raise CommandError("ARG")


def sort_notes(notes, field, descending):
    """Sort by the requested field, retaining ascending id on ties."""
    key = {
        "id": lambda note: note.id,
        "chapter": lambda note: note.chapter,
        "chars": lambda note: len(note.text),
        "weight": lambda note: note.weight,
    }[field]
    notes.sort(key=lambda note: note.id)
    notes.sort(key=key, reverse=descending)
    return notes


def search_notes(registry, args):
    no_unknown(args, {"book", "chapter_min", "chapter_max", "kind", "q", "sort", "order", "limit"})
    kind = args.get("kind", "").lower()
    if kind and kind not in ("note", "highlight"):
        raise CommandError("ARG")
    sort = args.get("sort", "id").lower()
    if sort not in ("id", "chapter", "chars", "weight"):
        raise CommandError("ARG")
    order = args.get("order", "asc").lower()
    if order not in ("asc", "desc"):
        raise CommandError("ARG")
    limit = within(parse_int(args.get("limit", "100")), 1, 100)
    low = parse_int(args["chapter_min"]) if "chapter_min" in args else 0
    high = parse_int(args["chapter_max"]) if "chapter_max" in args else 5000
    if low < 0 or high < 0 or low > high:
        raise CommandError("RANGE")
    query = args.get("q", "").lower()
    if len(query) > 64:
        raise CommandError("RANGE")
    book_id = None
    if "book" in args:
        book_id = validate_id(args["book"], "B")
        if registry.find_book(book_id) is None:
            raise CommandError("NOT_FOUND")
    matches = []
    for note in registry.notes:
        if book_id is not None and note.book != book_id:
            continue
        if kind and note.kind != kind:
            continue
        if low and note.chapter < low:
            continue
        if note.chapter > high:
            continue
        if query and query not in note.text.lower():
            continue
        matches.append(note)
    sort_notes(matches, sort, order == "desc")
    shown = matches[:limit]
    lines = [f"SEARCH count={len(matches)} shown={len(shown)}"]
    for note in shown:
        lines.append(
            f"SNOTE id={note.id} book={note.book} chapter={note.chapter} "
            f"kind={note.kind} chars={len(note.text)} weight={note.weight}"
        )
    return lines
