import sys

from parser import tokenize
from store import Engine
from mutations import cmd_event, cmd_rule, cmd_scan, cmd_ack
from history import undo_last
from query import cmd_list
from ranking import cmd_rank
from analytics import cmd_stats


def dispatch(engine, tokens, out):
    command = tokens[0]
    if command == "EVENT":
        cmd_event(engine, tokens, out)
    elif command == "RULE":
        cmd_rule(engine, tokens, out)
    elif command == "SCAN":
        cmd_scan(engine, tokens, out)
    elif command == "ACK":
        cmd_ack(engine, tokens, out)
    elif command == "LIST":
        cmd_list(engine, tokens, out)
    elif command == "RANK":
        cmd_rank(engine, tokens, out)
    elif command == "STATS":
        cmd_stats(engine, tokens, out)
    elif command == "UNDO":
        if len(tokens) != 1:
            out.append("ERR SYNTAX")
            return False
        action = undo_last(engine)
        if action is None:
            out.append("ERR EMPTY")
        else:
            out.append("OK UNDO " + action)
    elif command == "QUIT":
        if len(tokens) != 1:
            out.append("ERR SYNTAX")
            return False
        return True
    else:
        out.append("ERR UNKNOWN")
    return False


def run(text):
    engine = Engine()
    output = []
    for raw_line in text.splitlines():
        tokens = tokenize(raw_line)
        if not tokens:
            continue
        lines = []
        stop = dispatch(engine, tokens, lines)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


def main():
    return run(sys.stdin.read())


if __name__ == "__main__":
    sys.exit(main())
