"""Table-driven command router and stdin -> stdout loop."""

import sys

import search
from lexer import SyntaxFault, tokenize, command_of, field_map
from ops import OperationEngine

EXIT_WORDS = ("EXIT", "QUIT")

HANDLERS = {
    "INIT": OperationEngine.init,
    "REGISTER": OperationEngine.register,
    "MOVE": OperationEngine.move,
    "UNDO": OperationEngine.undo,
    "SCORE": OperationEngine.score,
    "LEADERBOARD": search.leaderboard_command,
    "STATE": OperationEngine.state,
}


def dispatch(engine, command, fields):
    handler = HANDLERS.get(command)
    if handler is None:
        raise SyntaxFault("UNKNOWN")
    return handler(engine, fields)


def run(stream, sink):
    """Consume raw lines, appending protocol output to sink; never raises."""
    engine = OperationEngine()
    for raw in stream:
        try:
            tokens = tokenize(raw.rstrip("\n"))
            if not tokens:
                continue
            command = command_of(tokens)
            if command in EXIT_WORDS:
                if len(tokens) != 1:
                    raise SyntaxFault("SYNTAX")
                break
            emitted = dispatch(engine, command, field_map(tokens))
        except SyntaxFault as fault:
            sink.append("ERR " + fault.code)
            continue
        for item in emitted:
            sink.append(item)
    return engine


def main():
    sink = []
    run(sys.stdin, sink)
    if sink:
        sys.stdout.write("\n".join(sink) + "\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
