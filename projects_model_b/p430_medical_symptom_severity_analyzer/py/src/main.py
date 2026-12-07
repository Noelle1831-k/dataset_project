"""stdin/stdout command router for the symptom severity analyzer."""
import sys
from lexer import tokenize, command_token, ascii_word, parse_int
from registry import Registry
from ops import OperationEngine
from search import filter_records, leaderboard
from metrics import format_report

def handle_filter(engine, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    symptom = ascii_word(args[0])
    low = parse_int(args[1], 0, 100)
    high = parse_int(args[2], 0, 100)
    if symptom is None or low is None or high is None or low > high:
        return ["ERR ARG"]
    return filter_records(engine.registry.records(), symptom, low, high)

def handle_leaderboard(engine, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    top_k = parse_int(args[0], 1, 10)
    if top_k is None:
        return ["ERR ARG"]
    return leaderboard(engine.registry.records(), top_k)

def handle_report(engine, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    if args[0].upper() == "ALL":
        return format_report("ALL", engine.registry.records())
    symptom = ascii_word(args[0])
    if symptom is None:
        return ["ERR ARG"]
    return format_report(symptom, engine.registry.by_symptom(symptom))

def run():
    engine = OperationEngine(Registry())
    for line in sys.stdin:
        tokens = tokenize(line)
        if not tokens:
            continue
        cmd = command_token(tokens[0])
        args = tokens[1:]
        if cmd in ("EXIT", "QUIT"):
            break
        if cmd == "LOG":
            out = engine.log(args)
        elif cmd == "UPDATE":
            out = engine.update(args)
        elif cmd == "REMOVE":
            out = engine.remove(args)
        elif cmd == "INSPECT":
            out = engine.inspect(args)
        elif cmd == "FILTER":
            out = handle_filter(engine, args)
        elif cmd == "LEADERBOARD":
            out = handle_leaderboard(engine, args)
        elif cmd == "REPORT":
            out = handle_report(engine, args)
        elif cmd == "ROLLBACK":
            out = engine.rollback(args)
        else:
            out = ["ERR SYNTAX"]
        for text in out:
            print(text)
    return 0

if __name__ == "__main__":
    sys.exit(run())
