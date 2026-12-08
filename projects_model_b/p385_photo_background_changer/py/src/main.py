"""Stdin/stdout command router for the photo background engine."""
import sys
from domain import is_identifier
from journal import JournalLog
from lexer import CommandError, check_keys, tokenize
from metrics import report_line, summary_line
from ops import OperationEngine
from registry import Repository
from search import filter_photos, row_line


def handle_report(pairs, repository):
    """Route detail reports and registry summaries."""
    check_keys(pairs, ("id",))
    if "id" in pairs:
        photo_id = pairs["id"]
        if not is_identifier(photo_id):
            raise CommandError("ARG")
        photo = repository.get(photo_id)
        if photo is None:
            raise CommandError("NOT_FOUND")
        return [report_line(photo)]
    return [summary_line(repository.all())]


def dispatch(parsed, repository, engine):
    """Execute one parsed command and return its output lines."""
    command = parsed.command
    pairs = parsed.pairs
    if command in ("EXIT", "QUIT"):
        if pairs:
            raise CommandError("SYNTAX")
        return [], True
    if command == "REGISTER":
        return engine.register(pairs), False
    if command == "MASK":
        return engine.mask(pairs), False
    if command == "REPLACE":
        return engine.replace(pairs), False
    if command == "REFINE":
        return engine.refine(pairs), False
    if command == "ROLLBACK":
        return engine.rollback(pairs), False
    if command == "FILTER":
        check_keys(pairs, ("bg_style", "state", "min_score", "max_score",
                           "sort", "order", "limit"))
        count, rows = filter_photos(repository.all(), pairs)
        return [f"OK FILTER count={count}"] + [row_line(row) for row in rows], False
    if command == "REPORT":
        return handle_report(pairs, repository), False
    raise CommandError("SYNTAX")


def main():
    """Read the line protocol until EOF or an explicit stop command."""
    repository = Repository()
    journal = JournalLog()
    engine = OperationEngine(repository, journal)
    for raw_line in sys.stdin:
        if not raw_line.strip():
            continue
        try:
            parsed = tokenize(raw_line)
            lines, stop = dispatch(parsed, repository, engine)
            for line in lines:
                print(line)
            if stop:
                return 0
        except CommandError as error:
            print(f"ERR {error.code}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
