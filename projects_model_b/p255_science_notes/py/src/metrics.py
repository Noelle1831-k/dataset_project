"""Integer-only statistical rollups and their canonical formatter."""
from domain import note_score
from lexer import allow, as_token


def compute_stats(books, notes):
    """Compute count, floor mean, lower median, p90, and lexical tie-break winners."""
    values = sorted(note.words for note in notes)
    total = sum(values)
    count = len(values)
    mean = total // count if count else 0
    median = values[(count - 1) // 2] if count else 0
    p90 = values[((9 * count + 9) // 10) - 1] if count else 0
    subjects = {}
    for note in notes:
        book = books.get(note.book)
        subject = book.subject if book is not None else "-"
        subjects[subject] = subjects.get(subject, 0) + note.words
    top_subject = min(subjects, key=lambda s: (-subjects[s], s)) if subjects else "-"
    top_nid = min((n for n in notes), key=lambda n: (-note_score(n), n.nid)).nid if notes else "-"
    return count, total, mean, median, p90, top_subject, top_nid


def query_stats(repo, args):
    """Execute mode=stats over all notes or one notebook."""
    allow(args, "mode", "book")
    raw = args.get("book", "*")
    if raw != "*":
        book = as_token(args, "book", "*")
        if repo.find_book(book) is None:
            from lexer import InputFault
            raise InputFault("NOT_FOUND")
        notes = [n for n in repo.notes.values() if n.book == book]
        book_count = 1
    else:
        notes = list(repo.notes.values())
        book_count = repo.book_count()
    count, total, mean, median, p90, top_subject, top_nid = compute_stats(repo.books, notes)
    line = (f"STATS notes={count} books={book_count} words_total={total} mean={mean} "
            f"median={median} p90={p90} top_subject={top_subject} top_nid={top_nid}")
    return [line]
