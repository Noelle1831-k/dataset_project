"""Table-driven stdin/stdout command router for the visualizer engine."""
import sys

from domain import DomainError
from journal import JournalLog
from lexer import LexError, tokenize
from metrics import build_report, format_concept, format_report
from ops import OperationEngine
from registry import Registry
from search import filter_concepts, leaderboard


def dispatch(tokens, engine):
    """Execute one tokenized command and return output lines plus stop flag."""
    command = tokens[0].upper()
    if command in ("EXIT", "QUIT"):
        if len(tokens) != 1:
            raise LexError("ARGS")
        return [], True
    if command == "REGISTER":
        concept = engine.register(tokens)
        return [f"OK REGISTER id={concept.concept_id} score={concept.score}"], False
    if command == "UPDATE":
        concept = engine.update(tokens)
        return [f"OK UPDATE id={concept.concept_id} score={concept.score}"], False
    if command == "REMOVE":
        concept = engine.remove(tokens)
        return [f"OK REMOVE id={concept.concept_id}"], False
    if command == "ROLLBACK":
        reverted = engine.rollback(tokens)
        return [f"OK ROLLBACK reverted={reverted}"], False
    if command == "FILTER":
        total, visible, _mode = filter_concepts(engine.registry, tokens[1:])
        lines = [f"RESULT total={total} shown={len(visible)}"]
        lines.extend(format_concept(item) for item in visible)
        return lines, False
    if command == "LEADERBOARD":
        rows = leaderboard(engine.registry, tokens)
        lines = [f"RESULT count={len(rows)}"]
        for rank, concept in enumerate(rows, 1):
            lines.append(f"RANK {rank} {concept.concept_id} {concept.score}")
        return lines, False
    if command == "REPORT":
        if len(tokens) != 1:
            raise LexError("ARGS")
        return [format_report(build_report(engine.registry))], False
    raise LexError("COMMAND")


def process_line(raw, engine):
    """Parse one raw line and translate protocol failures into ERR output."""
    tokens = tokenize(raw)
    if not tokens:
        return [], False
    try:
        return dispatch(tokens, engine)
    except (LexError, DomainError) as error:
        return [f"ERR {error.code}"], False


def main():
    """Run the line-oriented engine until EXIT, QUIT, or stdin EOF."""
    engine = OperationEngine(Registry(), JournalLog())
    for raw in sys.stdin:
        lines, stop = process_line(raw, engine)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
