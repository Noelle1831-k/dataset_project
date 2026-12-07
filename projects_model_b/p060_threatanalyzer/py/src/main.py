"""ThreatAnalyzer stdin/stdout command loop."""
import sys
from lexer import LexError, split_fields, tokenize
from metrics import render_rank, render_threat, report
from ops import OperationEngine
from search import filter_rows, leaderboard, rank_key

def dispatch(engine, tokens):
    command = tokens[0]
    if command in ("EXIT", "QUIT"):
        if len(tokens) != 1:
            raise LexError("arg")
        return True
    if command == "REGISTER":
        lines = engine.register(split_fields(tokens[1:]))
    elif command == "UPDATE":
        lines = engine.update(split_fields(tokens[1:]))
    elif command == "REMOVE":
        lines = engine.remove(split_fields(tokens[1:]))
    elif command == "ROLLBACK":
        lines = engine.rollback(split_fields(tokens[1:]))
    elif command == "FILTER":
        rows = filter_rows(engine.registry, tokens[1:])
        lines = [render_threat(threat) for threat in rows] + [f"COUNT {len(rows)}"]
    elif command == "LEADERBOARD":
        rows, metric = leaderboard(engine.registry, split_fields(tokens[1:]))
        lines = [render_rank(pos, threat, rank_key(threat, metric)) for pos, threat in enumerate(rows, 1)]
        lines.append(f"TOTAL {len(rows)}")
    elif command == "REPORT":
        if len(tokens) != 1:
            raise LexError("arg")
        lines = [report(engine.registry, engine.journal)]
    else:
        raise LexError("syntax")
    for line in lines:
        print(line)
    return False

def run(stream):
    engine = OperationEngine()
    for raw in stream:
        tokens = tokenize(raw)
        if not tokens:
            continue
        try:
            if dispatch(engine, tokens):
                break
        except LexError as exc:
            print(f"ERR {str(exc).upper()}")
    return 0

def main():
    return run(sys.stdin)

if __name__ == "__main__":
    raise SystemExit(main())
