"""Command router and stdin-to-stdout protocol loop."""
import sys

from domain import PLANETS, STRUCTURES
from journal import JournalLog
from lexer import COMMANDS, MAX_TICKS, MIN_TICKS, parse_int, tokenize, upper, valid_ident
from metrics import rank_lines, status_line
from ops import OperationEngine
from registry import Repository
from search import top_colonies

STOP_WORDS = ("EXIT", "QUIT")


def emit_reply(code, text):
    """Print either a successful payload or a stable error token."""
    if code == "OK":
        print(text)
    else:
        print(f"ERR {code}")


def main():
    """Read commands until EOF or an explicit stop word."""
    repo = Repository()
    journal = JournalLog()
    engine = OperationEngine(repo, journal)
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        command = upper(tokens[0])
        if command in STOP_WORDS:
            if len(tokens) == 1:
                break
            print("ERR ARG")
            continue
        if command not in COMMANDS:
            print("ERR SYNTAX")
            continue
        if command == "FOUND":
            if len(tokens) != 3 or not valid_ident(tokens[1]):
                print("ERR ARG")
            else:
                emit_reply(*engine.found(tokens[1], tokens[2].lower()))
        elif command == "BUILD":
            if len(tokens) != 3 or not valid_ident(tokens[1]):
                print("ERR ARG")
            else:
                emit_reply(*engine.build(tokens[1], tokens[2].lower()))
        elif command == "ADVANCE":
            ticks = parse_int(tokens[2], MIN_TICKS, MAX_TICKS) if len(tokens) == 3 else None
            if ticks is None or not valid_ident(tokens[1]):
                print("ERR ARG")
            else:
                emit_reply(*engine.advance(tokens[1], ticks))
        elif command == "DEMOLISH":
            if len(tokens) != 3 or not valid_ident(tokens[1]):
                print("ERR ARG")
            elif tokens[2].lower() not in STRUCTURES:
                print("ERR STRUCTURE")
            else:
                emit_reply(*engine.demolish(tokens[1], tokens[2].lower()))
        elif command == "STATUS":
            if len(tokens) != 2 or not valid_ident(tokens[1]):
                print("ERR ARG")
            else:
                colony = repo.find(tokens[1])
                print(status_line(colony) if colony is not None else "ERR NOT_FOUND")
        elif command == "RANK":
            if len(tokens) != 1:
                print("ERR ARG")
            else:
                for line in rank_lines(top_colonies(repo.all_items())):
                    print(line)
        elif command == "UNDO":
            if len(tokens) != 2 or not valid_ident(tokens[1]):
                print("ERR ARG")
            else:
                emit_reply(*engine.undo(tokens[1]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
