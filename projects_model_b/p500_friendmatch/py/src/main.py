"""FriendMatch stdin-to-stdout command router."""
import sys

from lexer import (LexError, tokenize, require_arity, decode_id, decode_int,
                   decode_word, decode_interests)
from registry import Registry
from journal import JournalLog
from ops import OperationEngine
from search import rank_matches, filter_profiles
from metrics import compute_stats, render_matches, render_filter, render_report


def build_runtime():
    """Construct the registry, journal, and operation engine once."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    return registry, journal, engine


def emit_error(code):
    print(f"ERR {code}")


def handle(command, args, registry, engine):
    """Route one decoded command; return False only for terminal verbs."""
    if command in ("EXIT", "QUIT"):
        return False
    if command == "REGISTER":
        require_arity(args, 4)
        pid = decode_id(args[0])
        age = decode_int(args[1], 18, 99)
        city = decode_word(args[2])
        interests = decode_interests(args[3])
        status, value = engine.register(pid, age, city, interests)
        if status == "OK":
            print(f"OK REGISTER {value}")
        else:
            emit_error(status)
    elif command == "UPDATE":
        require_arity(args, 4)
        pid = decode_id(args[0])
        age = decode_int(args[1], 18, 99)
        city = decode_word(args[2])
        interests = decode_interests(args[3])
        status, value = engine.update(pid, age, city, interests)
        if status == "OK":
            print(f"OK UPDATE {value}")
        else:
            emit_error(status)
    elif command == "REMOVE":
        require_arity(args, 1)
        status, value = engine.remove(decode_id(args[0]))
        if status == "OK":
            print(f"OK REMOVE {value}")
        else:
            emit_error(status)
    elif command == "MATCH":
        require_arity(args, 2)
        pid = decode_id(args[0])
        limit = decode_int(args[1], 1, 10)
        if registry.get(pid) is None:
            emit_error("NOT_FOUND")
        else:
            for line in render_matches(rank_matches(registry, pid, limit)):
                print(line)
    elif command == "FILTER":
        require_arity(args, 4)
        low = decode_int(args[0], 0, 120)
        high = decode_int(args[1], 0, 120)
        if low > high:
            raise LexError("BAD_ARG")
        city = None if args[2].lower() == "any" else decode_word(args[2])
        interest = None if args[3].lower() == "any" else decode_word(args[3])
        selected = filter_profiles(registry, low, high, city, interest)
        for line in render_filter(selected):
            print(line)
    elif command == "ROLLBACK":
        require_arity(args, 1)
        steps = decode_int(args[0], 0, 100)
        status, value = engine.rollback(steps)
        if status == "OK":
            print(f"ROLLBACK {value[0]} {value[1]}")
        else:
            emit_error(status)
    elif command == "REPORT":
        require_arity(args, 0)
        for line in render_report(compute_stats(registry)):
            print(line)
    else:
        emit_error("UNKNOWN")
    return True


def run():
    """Consume protocol lines until EOF or an explicit exit verb."""
    registry, journal, engine = build_runtime()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        tokens = tokenize(line)
        command = tokens[0].upper()
        try:
            if not handle(command, tokens[1:], registry, engine):
                break
        except LexError:
            emit_error("BAD_ARG")
    return 0


if __name__ == "__main__":
    sys.exit(run())
