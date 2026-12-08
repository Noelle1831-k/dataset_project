"""Command router and stdin-to-stdout shell loop."""
import sys
try:
    from .domain import INIT_KEYS
    from .journal import JournalLog
    from .lexer import decode_fields, tokenize
    from .metrics import compute_stats, query_lines, score_line
    from .ops import OperationEngine
    from .registry import Registry
    from .search import QUERY_KEYS, build_criteria, run_query
except ImportError:
    from domain import INIT_KEYS
    from journal import JournalLog
    from lexer import decode_fields, tokenize
    from metrics import compute_stats, query_lines, score_line
    from ops import OperationEngine
    from registry import Registry
    from search import QUERY_KEYS, build_criteria, run_query

def emit(text):
    print(text)

def dispatch(command, tokens, engine):
    if command == "INIT":
        fields = decode_fields(tokens, INIT_KEYS)
        code, challenge = engine.init(fields)
        if code != "OK":
            return ["ERR " + code], False
        return ["OK INIT " + challenge.cid], False
    if command == "MOVE":
        fields = decode_fields(tokens, ("id", "points", "cost"))
        code, challenge = engine.move(fields)
        if code != "OK":
            return ["ERR " + code], False
        return [("OK MOVE {} status={} score={} energy={} moves={}"
                 .format(challenge.cid, challenge.status, challenge.score,
                         challenge.energy, challenge.moves))], False
    if command == "UNDO":
        fields = decode_fields(tokens, ("id",))
        code, challenge = engine.undo(fields)
        if code != "OK":
            return ["ERR " + code], False
        return [("OK UNDO {} status={} score={} energy={} moves={}"
                 .format(challenge.cid, challenge.status, challenge.score,
                         challenge.energy, challenge.moves))], False
    if command == "SCORE":
        fields = decode_fields(tokens, ("id",))
        if fields is None or "id" not in fields:
            return ["ERR BAD_ARG"], False
        challenge = engine.registry.get(fields["id"])
        if challenge is None:
            return ["ERR NOT_FOUND"], False
        return [score_line(challenge)], False
    if command == "QUERY":
        fields = decode_fields(tokens, QUERY_KEYS)
        criteria = build_criteria(fields)
        if criteria is None:
            return ["ERR BAD_ARG"], False
        rows = run_query(engine.registry.all(), criteria)
        return query_lines(rows), False
    if command == "STATS":
        if tokens:
            return ["ERR BAD_ARG"], False
        return [compute_stats(engine.registry)], False
    return ["ERR UNKNOWN"], False

def run():
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        command = tokens[0].upper()
        if command in ("EXIT", "QUIT"):
            if len(tokens) > 1:
                emit("ERR BAD_ARG")
                continue
            break
        lines, stop = dispatch(command, tokens[1:], engine)
        for line in lines:
            emit(line)
        if stop:
            break
    return 0

if __name__ == "__main__":
    raise SystemExit(run())
