import sys

from journal import JournalLog
from lexer import LexError, parse_pairs, tokenize, require_keys
from metrics import build_report, format_node
from ops import OperationEngine
from registry import Registry
from search import run_filter


def handle_command(tokens, registry, journal, engine):
    command = tokens[0].upper()
    if command in ("EXIT", "QUIT"):
        return [], True
    pairs = parse_pairs(tokens[1:])
    if command == "REGISTER":
        return engine.register(pairs), False
    if command == "UPDATE":
        return engine.update(pairs), False
    if command == "REMOVE":
        return engine.remove(pairs), False
    if command == "INSPECT":
        require_keys(pairs, ("id",), ("id",))
        node = registry.get(pairs["id"])
        return ([format_node(node, journal.version)] if node else ["ERR NOT_FOUND"]), False
    if command == "FILTER":
        return run_filter(registry, pairs), False
    if command == "REPORT":
        require_keys(pairs, (), ())
        return [build_report(registry.all_nodes(), journal.version)], False
    if command == "ROLLBACK":
        return engine.rollback(pairs), False
    return ["ERR UNKNOWN_CMD"], False


def main():
    registry, journal = Registry(), JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            tokens = tokenize(line)
            lines, stop = handle_command(tokens, registry, journal, engine)
            for text in lines:
                print(text)
            if stop:
                break
        except LexError as error:
            print("ERR " + error.code)
    return 0


if __name__ == "__main__":
    sys.exit(main())
