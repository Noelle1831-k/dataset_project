"""Integer-only rollups, ranking, and canonical report rendering."""
from lexer import CommandError, parse_int, validate_id, within


def no_unknown(args, allowed):
    if set(args) - allowed:
        raise CommandError("ARG")


class MetricsCalculator:
    def book_stats(self, book, notes):
        chars = sum(len(note.text) for note in notes)
        weighted = sum(note.weight * len(note.text) for note in notes)
        weights = sum(note.weight for note in notes)
        count = len(notes)
        return {
            "notes": count,
            "chars": chars,
            "highlights": sum(1 for note in notes if note.kind == "highlight"),
            "avg_chars": chars // count if count else 0,
            "weighted": weighted,
            "avg_weight_bp": weights * 10000 // count if count else 0,
            "score": weighted * 10000 // book.pages,
            "max_chapter": max((note.chapter for note in notes), default=0),
        }

    def rank(self, registry, limit):
        rows = []
        for book in registry.books:
            stats = self.book_stats(book, registry.notes_for(book.id))
            rows.append((stats["score"], book.id, stats["notes"], stats["chars"]))
        rows.sort(key=lambda row: (-row[0], row[1]))
        return rows[:limit]

    def top_book(self, registry):
        rows = self.rank(registry, 1)
        return ("NONE", 0) if not rows else (rows[0][1], rows[0][0])


def report(registry, args):
    no_unknown(args, {"book", "mode", "limit"})
    mode = args.get("mode", "summary").lower()
    if mode not in ("summary", "leaderboard"):
        raise CommandError("ARG")
    limit = within(parse_int(args.get("limit", "3")), 1, 50)
    calc = MetricsCalculator()
    if mode == "leaderboard":
        if "book" in args:
            raise CommandError("ARG")
        rows = calc.rank(registry, limit)
        lines = [f"LEADERBOARD count={len(rows)}"]
        for index, row in enumerate(rows, 1):
            lines.append(f"RANK rank={index} id={row[1]} score={row[0]} notes={row[2]} chars={row[3]}")
        return lines
    if "book" in args:
        book_id = validate_id(args["book"], "B")
        book = registry.find_book(book_id)
        if book is None:
            raise CommandError("NOT_FOUND")
        stats = calc.book_stats(book, registry.notes_for(book_id))
        return [
            f"REPORT book={book.id} pages={book.pages} notes={stats['notes']} chars={stats['chars']} "
            f"highlights={stats['highlights']} avg_chars={stats['avg_chars']} "
            f"weighted_chars={stats['weighted']} avg_weight_bp={stats['avg_weight_bp']} "
            f"score={stats['score']} max_chapter={stats['max_chapter']}"
        ]
    all_stats = [calc.book_stats(book, registry.notes_for(book.id)) for book in registry.books]
    notes = sum(row["notes"] for row in all_stats)
    chars = sum(row["chars"] for row in all_stats)
    highlights = sum(row["highlights"] for row in all_stats)
    weighted = sum(row["weighted"] for row in all_stats)
    top_id, top_score = calc.top_book(registry)
    return [
        f"REPORT books={len(registry.books)} notes={notes} chars={chars} highlights={highlights} "
        f"avg_chars={chars // notes if notes else 0} weighted_chars={weighted} "
        f"top_book={top_id} top_score={top_score}"
    ]
