"""Table-driven command router and stdin -> stdout engine."""
import sys
from typing import List

import domain
import metrics
import search
from lexer import LexError, parse_pairs, parse_source, parse_uint, tokenize
from ops import OperationEngine

FILTER_KEYS = {"status", "min_severity", "min_confidence", "source", "limit"}

def _optional_status(token: str) -> str:
    """Decode a filter status, allowing ANY and mapping errors onto protocol codes."""
    if token.upper() == "ANY":
        return "ANY"
    try:
        return domain.parse_status(token)
    except ValueError:
        raise LexError("ARG")

def handle_filter(engine: OperationEngine, args: List[str]) -> List[str]:
    """Apply predicates and emit a count-prefixed result set."""
    pairs = parse_pairs(args, FILTER_KEYS)
    status = "ANY" if "status" not in pairs else _optional_status(pairs["status"])
    min_severity = 1 if "min_severity" not in pairs else parse_uint(pairs["min_severity"], 1, 5)
    min_confidence = (0 if "min_confidence" not in pairs
                      else parse_uint(pairs["min_confidence"], 0, 10000))
    source = None if "source" not in pairs else parse_source(pairs["source"])
    limit = 200 if "limit" not in pairs else parse_uint(pairs["limit"], 1, 200)
    hits = search.filter_records(engine.registry.snapshot(), status,
                                 min_severity, min_confidence, source, limit)
    lines = ["OK FILTER count=%d" % len(hits)]
    for item in hits:
        lines.append("THREAT " + metrics.format_record(item))
    return lines

def handle_leaderboard(engine: OperationEngine, args: List[str]) -> List[str]:
    """Rank the top OPEN threats by risk then identifier."""
    if len(args) > 1:
        raise LexError("SYNTAX")
    count = 3 if not args else parse_uint(args[0], 1, 50)
    ranked = search.top_open(engine.registry.snapshot(), count)
    lines = ["OK LEADERBOARD count=%d" % len(ranked)]
    rank = 0
    for item in ranked:
        rank += 1
        lines.append(metrics.format_rank(rank, item))
    return lines

def handle_report(engine: OperationEngine, args: List[str]) -> List[str]:
    """Print the single aggregate statistics line."""
    if args:
        raise LexError("SYNTAX")
    stats = metrics.compute_report(engine.registry.snapshot())
    return [metrics.format_report(stats)]

def dispatch(engine: OperationEngine, tokens: List[str]) -> List[str]:
    """Route one tokenized line to its command handler."""
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "REGISTER":
        return engine.handle_register(args)
    if command == "UPDATE":
        return engine.handle_update(args)
    if command == "REMOVE":
        return engine.handle_remove(args)
    if command == "ROLLBACK":
        return engine.handle_rollback(args)
    if command == "FILTER":
        return handle_filter(engine, args)
    if command == "LEADERBOARD":
        return handle_leaderboard(engine, args)
    if command == "REPORT":
        return handle_report(engine, args)
    raise LexError("SYNTAX")

def run(lines: List[str]) -> List[str]:
    """Execute the protocol over an in-memory list of input lines."""
    engine = OperationEngine()
    output: List[str] = []
    for raw in lines:
        try:
            tokens = tokenize(raw)
        except LexError as err:
            output.append("ERR " + err.code)
            continue
        if not tokens:
            continue
        command = tokens[0].upper()
        if command in ("EXIT", "QUIT"):
            if len(tokens) > 1:
                output.append("ERR SYNTAX")
                continue
            break
        try:
            output.extend(dispatch(engine, tokens))
        except LexError as err:
            output.append("ERR " + err.code)
        except (ValueError, KeyError):
            output.append("ERR ARG")
    return output

def main() -> None:
    """Read all stdin, execute, and print one response line per output."""
    for line in run(sys.stdin.read().splitlines()):
        print(line)

if __name__ == "__main__":
    main()
