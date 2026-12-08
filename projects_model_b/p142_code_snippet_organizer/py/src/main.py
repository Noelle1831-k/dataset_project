"""Table-driven command router and stdin to stdout session loop."""

import sys

import lexer
import ops

STOP_VERBS = ("EXIT", "QUIT", "EOF")


def handle_line(engine, line, sink):
    """Emit at most one logical response; False means stop the session."""
    tokens = lexer.split_tokens(line)
    if not tokens:
        return True
    try:
        verb = lexer.parse_verb(tokens)
    except lexer.TokenError as err:
        sink.write("ERR %s\n" % err.code)
        return True
    if verb in STOP_VERBS:
        return False
    if verb not in ops.VERBS:
        sink.write("ERR UNKNOWN\n")
        return True
    try:
        fields = lexer.parse_pairs(tokens[1:])
    except lexer.TokenError as err:
        sink.write("ERR %s\n" % err.code)
        return True
    success, payload = engine.dispatch(verb, fields)
    if success:
        for row in payload:
            sink.write(row + "\n")
    else:
        sink.write("ERR %s\n" % payload)
    return True


def run(stream, sink):
    """Drain stdin line by line until a stop verb or end of file."""
    engine = ops.OperationEngine()
    while True:
        raw = stream.readline()
        if raw == "":
            break
        line = raw.strip()
        if not line:
            continue
        if not handle_line(engine, line, sink):
            break


def main():
    run(sys.stdin, sys.stdout)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
