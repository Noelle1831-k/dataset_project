"""Protocol router: stdin line loop, verb dispatch and error containment."""
import sys

from lexer import ProtocolError, tokenize
from ops import OperationEngine

TERMINATORS = ("EXIT", "QUIT")


def route(engine, line):
    """Parses and executes one non-blank line; returns (lines, stop flag)."""
    verb, fields = tokenize(line)
    if verb in TERMINATORS:
        return [], True
    return engine.handle(verb, fields), False


def run(stream, out):
    """Consumes the stream until EOF or an explicit terminator."""
    engine = OperationEngine()
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            lines, stop = route(engine, line)
        except ProtocolError as err:
            out.write("ERR %s\n" % err.code)
            continue
        for text in lines:
            out.write(text + "\n")
        if stop:
            break
    return 0


def main():
    """Entry point mirroring the strict stdin -> stdout contract."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(main())
