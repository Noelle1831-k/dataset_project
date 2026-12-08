"""stdin/stdout command router for the unit-converter engine."""
import sys

from domain import DomainError, DEFAULT_K
from journal import JournalLog
from lexer import LexError, decode_int, decode_name, parse_pairs, require_keys
from metrics import rank_lines, record_line, stats_line
from ops import OperationEngine
from registry import Repository
from search import filter_records, leaderboard


def route(tokens, engine, repository, journal):
    """Execute one tokenized command and return output lines plus stop flag."""
    command = tokens[0].upper()
    if command in ("EXIT", "QUIT"):
        if len(tokens) != 1:
            raise LexError("BAD_SYNTAX")
        return [], True
    if command == "DEFINE":
        return engine.define(tokens[1:]), False
    if command == "UPDATE":
        return engine.update(tokens[1:]), False
    if command == "REMOVE":
        return engine.remove(tokens[1:]), False
    if command == "CONVERT":
        return engine.convert(tokens[1:]), False
    if command == "FILTER":
        pairs = parse_pairs(tokens[1:], {"category", "from"})
        require_keys(pairs, ("category",), ("from",))
        category = decode_name(pairs["category"])
        source = decode_name(pairs["from"]) if "from" in pairs else None
        records = filter_records(repository, category, source)
        return [stats_line(records)] + [record_line(item) for item in records], False
    if command == "LEADERBOARD":
        pairs = parse_pairs(tokens[1:], {"category", "k"})
        require_keys(pairs, ("category",), ("k",))
        category = decode_name(pairs["category"])
        k = decode_int(pairs["k"]) if "k" in pairs else DEFAULT_K
        if k < 1 or k > 100:
            raise LexError("BAD_INT")
        return rank_lines(leaderboard(repository, category, k)), False
    if command == "ROLLBACK":
        pairs = parse_pairs(tokens[1:], {"steps"})
        require_keys(pairs, ("steps",))
        steps = decode_int(pairs["steps"])
        if steps < 1:
            raise ValueError("NO_HISTORY")
        count, seq, records = journal.rollback(repository, steps)
        return ["OK ROLLBACK steps=%d records=%d seq=%d" %
                (count, records, seq)], False
    raise LexError("UNKNOWN_COMMAND")


def run():
    """Consume standard input until EOF, printing one response per command."""
    repository = Repository()
    journal = JournalLog()
    engine = OperationEngine(repository, journal)
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            lines, stop = route(line.split(), engine, repository, journal)
        except (LexError, DomainError, ValueError) as error:
            code = getattr(error, "code", None) or str(error) or "BAD_SYNTAX"
            print("ERR " + code)
            continue
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
